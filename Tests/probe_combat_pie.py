"""Run the animated combat checks in PIE on L_Dev_Movement at a fixed 60 Hz.

Launch the editor with -MBCombatTraining and -ExecCmds="py Tests/probe_combat_pie.py".
Set MB_COMBAT_REPORT to an absolute path for the observed results.
"""

import json
import os
from pathlib import Path
import time
import traceback

import unreal as u


report = {}
output = Path(os.environ['MB_COMBAT_REPORT'])
editor = u.get_editor_subsystem(u.UnrealEditorSubsystem)
level = u.get_editor_subsystem(u.LevelEditorSubsystem)
started = time.monotonic()
probe = None


def verify(label, passed, **observations):
    report[label] = dict(passed=bool(passed), **observations)


def distance(a, b):
    return (a - b).length()


def frames(count):
    for _ in range(count):
        yield


def run(world, pawn):
    combat = pawn.get_component_by_class(u.MBCombatComponent)
    vitals = pawn.get_component_by_class(u.MBVitalsComponent)
    mesh = pawn.mesh
    anim = mesh.get_anim_instance()
    dummies = u.GameplayStatics.get_all_actors_of_class(world, u.MBTrainingDummy)
    assert len(dummies) == 2
    dummy = dummies[0]
    health = dummy.get_component_by_class(u.MBVitalsComponent)
    origin = pawn.get_actor_location()
    forward = pawn.get_actor_forward_vector()

    def key(name, pressed):
        u.SystemLibrary.execute_console_command(world, f'Input.{"+" if pressed else "-"}key {name}')

    def place(actor, offset):
        actor.set_actor_location(origin + forward * offset, False, True)

    def hand(name):
        return mesh.get_socket_location(name)

    def montage_name():
        montage = anim.get_current_active_montage()
        return montage.get_name() if montage else None

    place(dummy, 97)
    place(dummies[1], 450)
    yield from frames(10)
    hp = health.get_health()
    assert vitals.spend_stamina(vitals.get_stamina() - 11)
    initial_stamina = vitals.get_stamina()
    attempted = combat.attack(False)
    yield from frames(58)
    verify('insufficient stamina', not attempted and health.get_health() == hp and montage_name() is None,
           stamina=initial_stamina, health=health.get_health())

    for heavy, cost, damage, side, montage in (
        (False, 12, 25, 'hand_l', 'AM_PunchLight'),
        (True, 24, 45, 'hand_r', 'AM_PunchHeavy'),
    ):
        # The second attempt starts after replenishing through normal regeneration.
        yield from frames(125)
        assert vitals.spend_stamina(vitals.get_stamina() - cost)
        before = health.get_health()
        initial = hand(side)
        accepted = combat.attack(heavy)
        verify(montage + ' exact payment', accepted and vitals.get_stamina() == 0 and combat.has_paid_attack(), stamina=vitals.get_stamina())
        samples = []
        for _ in range(69):
            yield
            active = anim.get_current_active_montage()
            samples.append((montage_name(), str(combat.get_state()), health.get_health(), distance(initial, hand(side)),
                            anim.montage_get_position(active) if active else None))
        changes = [row for i, row in enumerate(samples) if row[2] != (samples[i - 1][2] if i else before)]
        visible = max(row[3] for row in samples if row[0] == montage)
        verify(montage + ' animated contact', len(changes) == 1 and abs(before - health.get_health() - damage) < 0.01
               and 'ACTIVE' in changes[0][1] and visible > 30.0 and not combat.has_paid_attack(),
               damage=before - health.get_health(), changes=changes, max_hand_travel_cm=visible)

    yield from frames(325)
    before = health.get_health()
    place(dummy, 260)
    assert combat.attack(False)
    yield from frames(61)
    verify('outside contact range', health.get_health() == before)

    for during in (False, True):
        assert combat.attack(False)
        if during:
            for _ in range(20):
                if 'ACTIVE' in str(combat.get_state()):
                    break
                yield
            assert 'ACTIVE' in str(combat.get_state())
        anim.montage_stop(0.08, anim.get_current_active_montage())
        place(dummy, 97)
        yield from frames(36)
        verify('interruption during contact' if during else 'interruption before contact',
               not combat.has_paid_attack() and 'IDLE' in str(combat.get_state()) and health.get_health() == before)
        place(dummy, 260)

    rest_hand = hand('hand_l')
    key('RightMouseButton', True)
    yield from frames(20)
    held_hand = hand('hand_l')
    held = montage_name() == 'AM_Block' and 'BLOCKING' in str(combat.get_state())
    max_drift = 0.0
    for _ in range(80):
        yield
        held &= montage_name() == 'AM_Block' and 'BLOCKING' in str(combat.get_state())
        max_drift = max(max_drift, distance(held_hand, hand('hand_l')))
    key('RightMouseButton', False)
    yield from frames(12)
    guard_offset = distance(rest_hand, held_hand)
    verify('held guard and release', held and max_drift < 4 and guard_offset > 8
           and distance(rest_hand, hand('hand_l')) < 8 and montage_name() is None,
           max_held_hand_drift_cm=max_drift, guard_offset_cm=guard_offset)

    key('LeftAlt', True)
    yield
    key('LeftAlt', False)
    saw_roll = False
    pelvis_low = float('inf')
    stand_up_position = None
    for i in range(64):
        yield
        saw_roll |= montage_name() == 'AM_Dodge' and 'DODGING' in str(combat.get_state())
        pelvis_low = min(pelvis_low, hand('pelvis').z - pawn.get_actor_location().z)
        if i == 38:
            stand_up_position = pawn.get_actor_location()
    travel = distance(origin, pawn.get_actor_location())
    tail_travel = distance(stand_up_position, pawn.get_actor_location())
    verify('animated dodge', saw_roll and pelvis_low < -40 and 50 < travel < 180 and tail_travel < 2
           and pawn.get_velocity().length() < 1 and montage_name() is None,
           travel_cm=travel, stand_up_travel_cm=tail_travel, min_pelvis_relative_z=pelvis_low)

    wall_start = pawn.get_actor_location()
    blocker = dummies[1]
    blocker.set_actor_location(wall_start + forward * 96, False, True)
    assert combat.dodge()
    yield from frames(64)
    blocked_travel = distance(wall_start, pawn.get_actor_location())
    verify('dodge intercepts collision', 5 < blocked_travel < 35 and pawn.get_velocity().length() < 1,
           travel_cm=blocked_travel)
    place(blocker, 900)
    place(dummy, 750)

    from_position = pawn.get_actor_location()
    key('W', True)
    yield from frames(18)
    key('SpaceBar', True)
    yield from frames(3)
    key('SpaceBar', False)
    apex = from_position.z
    for _ in range(39):
        yield
        apex = max(apex, pawn.get_actor_location().z)
    key('W', False)
    movement_travel = distance(pawn.get_actor_location(), from_position)
    verify('movement and jump', movement_travel > 100 and 30 < apex - from_position.z < 50,
           rise_cm=apex - from_position.z, travel_cm=movement_travel)


    # Founder regression: full-body guard is a planted stance, not a sliding walk.
    # Use a clear part of the courtyard and keep the dummy away from the test.
    move = pawn.character_movement
    pc = pawn.get_controller()
    place(dummy, 1000)
    place(blocker, 1200)

    def reset_position():
        pawn.set_actor_location(origin, False, True)
        pawn.set_actor_rotation(u.Rotator(yaw=0), False)
        pc.set_control_rotation(u.Rotator(yaw=90))
        move.stop_movement_immediately()

    reset_position()
    yield from frames(120)
    key('RightMouseButton', True)
    yield from frames(12)
    guard_start = pawn.get_actor_location()
    key('W', True)
    key('LeftShift', True)
    key('SpaceBar', True)
    yield from frames(3)
    key('SpaceBar', False)
    yield from frames(30)
    guard_travel = distance(guard_start, pawn.get_actor_location())
    still_guarding = montage_name() == 'AM_Block' and 'BLOCKING' in str(combat.get_state())
    key('LeftShift', False)
    key('RightMouseButton', False)
    yield from frames(24)
    released_travel = distance(guard_start, pawn.get_actor_location())
    key('W', False)
    yield from frames(12)
    verify('guard planted and movement resumes', still_guarding and guard_travel < 2
           and released_travel > 30 and montage_name() is None,
           guard_travel_cm=guard_travel, released_travel_cm=released_travel)

    # Camera yaw 90 degrees: W is world +Y and D is world -X.
    # Inject movement and dodge in the same frame to cover input dispatch order.
    for label, keys, expected in (
        ('forward', ('W',), u.Vector(0, 1, 0)),
        ('backward', ('S',), u.Vector(0, -1, 0)),
        ('left', ('A',), u.Vector(1, 0, 0)),
        ('right', ('D',), u.Vector(-1, 0, 0)),
        ('diagonal', ('W', 'D'), u.Vector(-0.70710678, 0.70710678, 0)),
        ('neutral', (), u.Vector(1, 0, 0)),
    ):
        yield from frames(125)
        reset_position()
        yield from frames(5)
        start = pawn.get_actor_location()
        for name in keys:
            key(name, True)
        key('LeftAlt', True)
        yield from frames(2)
        key('LeftAlt', False)
        for name in keys:
            key(name, False)
        saw_roll = False
        for _ in range(64):
            saw_roll |= montage_name() == 'AM_Dodge' and 'DODGING' in str(combat.get_state())
            yield
        delta = pawn.get_actor_location() - start
        planar = (delta.x ** 2 + delta.y ** 2) ** 0.5
        alignment = (delta.x * expected.x + delta.y * expected.y) / max(planar, 0.001)
        verify('camera relative dodge ' + label, saw_roll and 50 < planar < 180
               and alignment > 0.94 and pawn.get_velocity().length() < 1,
               travel_cm=planar, direction_dot=alignment, dx=delta.x, dy=delta.y)

    # A held movement key is also retained when the guard suppresses locomotion.
    yield from frames(125)
    reset_position()
    yield from frames(5)
    key('RightMouseButton', True)
    key('A', True)
    yield from frames(15)
    start = pawn.get_actor_location()
    key('LeftAlt', True)
    yield from frames(2)
    key('LeftAlt', False)
    key('A', False)
    key('RightMouseButton', False)
    yield from frames(64)
    delta = pawn.get_actor_location() - start
    planar = (delta.x ** 2 + delta.y ** 2) ** 0.5
    verify('directional dodge from guard', 50 < planar < 180 and delta.x / max(planar, 0.001) > 0.94,
           travel_cm=planar, dx=delta.x, dy=delta.y)


def tick(_delta):
    global probe
    try:
        assert time.monotonic() - started < 180, 'PIE probe timed out'
        world = editor.get_game_world()
        pawn = u.GameplayStatics.get_player_pawn(world, 0) if world else None
        if not pawn:
            return
        if probe is None:
            probe = run(world, pawn)
        next(probe)
        return
    except StopIteration:
        pass
    except Exception:
        report['error'] = traceback.format_exc()
        u.log_error(report['error'])
    output.write_text(json.dumps(report, indent=2), encoding='utf-8')
    u.unregister_slate_post_tick_callback(handle)
    level.editor_request_end_play()
    u.SystemLibrary.execute_console_command(editor.get_editor_world(), 'QUIT_EDITOR')


handle = u.register_slate_post_tick_callback(tick)
level.editor_request_begin_play()
