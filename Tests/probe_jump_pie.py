"""Unattended editor probe. Launch with -ExecCmds="py Tests/probe_jump_pie.py".

Use a fixed 60 Hz simulation. MB_JUMP_REPORT names the output JSON.
MB_JUMP_COMPARE=1 also samples candidate settings on this transient PIE pawn.
"""

import json
import os
import time
import traceback
from pathlib import Path

import unreal


level = unreal.get_editor_subsystem(unreal.LevelEditorSubsystem)
editor = unreal.get_editor_subsystem(unreal.UnrealEditorSubsystem)
report = {"runs": []}
output = Path(os.environ["MB_JUMP_REPORT"])
cases = [("configured", None)]
if os.getenv("MB_JUMP_COMPARE") == "1":
    cases += [("short", (320, 1.5, 0.15, 90)), ("previous", (410, 1.45, 0.25, 90))]
elif os.getenv("MB_JUMP_COURSE") == "1":
    cases += [("hold_forward", None), ("standing", None)]
frame = 0
case = 0
started = time.monotonic()
course = None


def finish():
    output.write_text(json.dumps(report, indent=2), encoding="utf-8")
    unreal.unregister_slate_post_tick_callback(handle)
    level.editor_request_end_play()
    unreal.SystemLibrary.execute_console_command(editor.get_editor_world(), "QUIT_EDITOR")


def key(world, name, down):
    unreal.SystemLibrary.execute_console_command(world, "Input." + ("+" if down else "-") + "key " + name)


def courtyard(world, pawn):
    """Exercise the physical map with the normal key mappings at a fixed 60 Hz."""
    checks = report["course"] = {}
    pc = pawn.get_controller()
    move = pawn.character_movement
    camera = unreal.GameplayStatics.get_player_camera_manager(world, 0)
    def reset(x, y, yaw=0):
        pawn.set_actor_location(unreal.Vector(x, y, 100), False, True)
        move.stop_movement_immediately()
        pc.set_control_rotation(unreal.Rotator(yaw=yaw))
    def wait(frames):
        for _ in range(frames):
            yield
    def speed():
        v = pawn.get_velocity()
        return (v.x * v.x + v.y * v.y) ** 0.5
    reset(0, 0)
    key(world, "W", True)
    yield from wait(45)
    checks["jog"] = speed()
    key(world, "D", True)
    yield from wait(20)
    checks["diagonal"] = speed()
    key(world, "D", False)
    key(world, "LeftControl", True)
    yield from wait(3)
    key(world, "LeftControl", False)
    yield from wait(30)
    checks["walk"] = speed()
    key(world, "LeftShift", True)
    yield from wait(40)
    checks["sprint"] = speed()
    key(world, "LeftShift", False)
    yield from wait(30)
    checks["release_sprint"] = speed()
    key(world, "LeftControl", True)
    yield from wait(3)
    key(world, "LeftControl", False)
    for label, x, y, yaw, duration in [
        ("ramp15", 400, -1500, 0, 104), ("ramp30", 400, -1000, 0, 104),
        ("ramp45", 400, -500, 0, 104), ("stairs", -680, -1000, 180, 88),
        ("ledge", 1110, 1500, 0, 90),
    ]:
        reset(x, y, yaw)
        heights = []
        for i in range(duration):
            if label == "ledge" and i in (17, 21):
                key(world, "SpaceBar", i == 17)
            heights.append(pawn.get_actor_location().z)
            yield
        checks[label] = dict(peak_z=max(heights), end_x=pawn.get_actor_location().x)
    key(world, "W", False)
    for label, x, y, yaw in [("clear", 0, 0, 0), ("tunnel", 0, 1350, 90),
                             ("corner", -1810, 1590, 90)]:
        reset(x, y, yaw)
        yield from wait(60)
        checks[label + "_camera_distance"] = (camera.get_camera_location()-pawn.get_actor_location()).length()
        checks[label + "_mesh_hidden"] = pawn.mesh.get_editor_property("owner_no_see")
    reset(0, 0)
    yield from wait(45)
    for value in (1, -1):
        unreal.SystemLibrary.execute_console_command(world, f"Input.+key Mouse2D X=1 Y={value * 20}")
        yield from wait(95)
        rot = pc.get_control_rotation()
        checks[f"mouse_{value}"] = [rot.pitch, rot.yaw]
        key(world, "Mouse2D", False)
    # Identical camera and light geometry for a qualitative rendering comparison.
    pc.set_control_rotation(unreal.Rotator(pitch=-10, yaw=18))
    for name, commands in [("default", []), ("ssr", ["r.DynamicGlobalIlluminationMethod 0", "r.ReflectionMethod 2"])]:
        for command in commands:
            unreal.SystemLibrary.execute_console_command(world, command)
        yield from wait(90)
        file = output.parent / (name + ".png")
        unreal.SystemLibrary.execute_console_command(world, f"Shot -nosuffix filename={file.as_posix()}")
        yield from wait(10)


def tick(_delta):
    global case, frame, course
    try:
        if time.monotonic() - started > 100:
            raise TimeoutError("PIE probe timed out")
        world = editor.get_game_world()
        if not world:
            return
        pawn = unreal.GameplayStatics.get_player_character(world, 0)
        if not pawn:
            return
        if course is not None:
            if next(course, True):
                finish()
            return
        move = pawn.character_movement
        if frame == 0:
            label, settings = cases[case]
            if settings:
                (move.jump_z_velocity, move.gravity_scale,
                 move.air_control, move.braking_deceleration_falling) = settings
            pawn.set_actor_location(unreal.Vector(0, 0, 100), False, True)
            move.stop_movement_immediately()
            mesh = pawn.mesh
            if case == 0:
                report["bones"] = [str(mesh.get_bone_name(i)) for i in range(mesh.get_num_bones())]
                report["anim_class"] = mesh.get_anim_instance().get_class().get_path_name()
            report["runs"].append(dict(label=label, jump_z=move.jump_z_velocity,
                gravity_scale=move.gravity_scale, gravity_z=move.get_gravity_z(),
                air_control=move.air_control, braking=move.braking_deceleration_falling,
                jump_count=pawn.jump_max_count, samples=[]))
        # Compare horizontal inputs on the same terrain and try a second jump in mid-air.
        label = cases[case][0]
        if frame == 20 and label != "standing":
            key(world, "W", True)
        if frame in (65, 78):
            key(world, "SpaceBar", True)
        if (frame == 65 and label != "hold_forward") or frame == 135:
            key(world, "W", False)
        if frame in (68, 81):
            key(world, "SpaceBar", False)
        if case == 0 and os.getenv("MB_JUMP_COURSE") == "1" and frame in (68, 84, 104):
            file = output.parent / f"jump-{frame}.png"
            unreal.SystemLibrary.execute_console_command(world, f"Shot -nosuffix filename={file.as_posix()}")
        if frame >= 60:
            pos = pawn.get_actor_location()
            vel = pawn.get_velocity()
            camera = unreal.GameplayStatics.get_player_camera_manager(world, 0)
            mesh = pawn.mesh
            report["runs"][-1]["samples"].append(dict(frame=frame,
                time=unreal.GameplayStatics.get_time_seconds(world), z=pos.z, x=pos.x,
                vx=vel.x, vz=vel.z, falling=move.is_falling(),
                camera_z=camera.get_camera_location().z,
                landing_compression=pawn.get_landing_compression(),
                foot_l=mesh.get_socket_location("foot_l").z, foot_r=mesh.get_socket_location("foot_r").z))
        frame += 1
        if frame == 155:
            frame = 0
            case += 1
            if case == len(cases):
                if os.getenv("MB_JUMP_COURSE") == "1":
                    course = courtyard(world, pawn)
                else:
                    finish()
    except Exception:
        report["error"] = traceback.format_exc()
        unreal.log_error(report["error"])
        finish()


level.editor_request_begin_play()
handle = unreal.register_slate_post_tick_callback(tick)
