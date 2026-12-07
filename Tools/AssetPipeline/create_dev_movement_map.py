"""
Creates the Milestone A greybox test map: /Game/Maps/Dev/L_Dev_Movement

Run inside the Unreal Editor (not from a normal Python shell):
    Tools > Execute Python Script... > select this file
or in the Output Log's Python console:
    exec(open(r"<repo>/Tools/AssetPipeline/create_dev_movement_map.py").read())

What it builds (all from /Engine/BasicShapes, so no third-party assets):
  - 60 m x 60 m floor, sun, sky light, sky atmosphere, fog, PlayerStart
  - Ramps at 15, 30 and 45 degrees (walkable-slope check; default walkable limit is ~44.8 deg)
  - A staircase with 20 cm steps (step-up check; default max step height is 45 cm)
  - A low tunnel and a wall corner (camera-collision checks)
  - A 2 m ledge (jump-height check: should NOT be reachable with default jump)

Safe to re-run: it refuses to overwrite an existing map unless OVERWRITE is True.
Status: written for UE 5.8's Python API; not yet executed (see Docs/TEST_PLAN.md).
"""

import math

import unreal

MAP_PATH = "/Game/Maps/Dev/L_Dev_Movement"
OVERWRITE = False

CUBE = "/Engine/BasicShapes/Cube.Cube"  # 100 cm cube, pivot at centre

actor_subsystem = unreal.get_editor_subsystem(unreal.EditorActorSubsystem)
level_subsystem = unreal.get_editor_subsystem(unreal.LevelEditorSubsystem)


def spawn(actor_class, label, location, rotation=(0.0, 0.0, 0.0)):
    """rotation is (pitch, yaw, roll) in degrees."""
    actor = actor_subsystem.spawn_actor_from_class(
        actor_class,
        unreal.Vector(*location),
        unreal.Rotator(roll=rotation[2], pitch=rotation[0], yaw=rotation[1]),
    )
    actor.set_actor_label(label)
    actor.set_folder_path("Greybox")
    return actor


def block(label, location, size_cm, rotation=(0.0, 0.0, 0.0)):
    """Spawns a cube scaled to size_cm = (x, y, z) in centimetres, centred on location."""
    actor = spawn(unreal.StaticMeshActor, label, location, rotation)
    mesh_component = actor.static_mesh_component
    mesh_component.set_static_mesh(unreal.load_asset(CUBE))
    actor.set_actor_scale3d(unreal.Vector(size_cm[0] / 100.0, size_cm[1] / 100.0, size_cm[2] / 100.0))
    return actor


def build_lighting():
    sun = spawn(unreal.DirectionalLight, "Sun", (0, 0, 1000), (-40.0, 30.0, 0.0))
    sun.light_component.set_editor_property("atmosphere_sun_light", True)
    sun.set_folder_path("Lighting")

    sky = spawn(unreal.SkyLight, "SkyLight", (0, 0, 800))
    sky.light_component.set_editor_property("real_time_capture", True)
    sky.set_folder_path("Lighting")

    spawn(unreal.SkyAtmosphere, "SkyAtmosphere", (0, 0, 0)).set_folder_path("Lighting")
    spawn(unreal.ExponentialHeightFog, "HeightFog", (0, 0, 0)).set_folder_path("Lighting")


def build_greybox():
    block("Floor", (0, 0, -50), (6000, 6000, 100))

    # Ramps: 600 cm slabs rising along +X. Centre height is chosen so the low edge meets the floor.
    for index, angle in enumerate((15.0, 30.0, 45.0)):
        y = -1500 + index * 500
        centre_z = 300.0 * math.sin(math.radians(angle))
        block(f"Ramp_{int(angle)}deg", (800, y, centre_z), (600, 300, 20), (angle, 0.0, 0.0))

    # Staircase: 10 solid steps, 20 cm rise, 35 cm run, climbing toward -X.
    for step in range(10):
        top = (step + 1) * 20.0
        block(f"Stair_{step:02d}", (-800 - step * 35, -1000, top / 2.0), (35, 300, top))

    # Low tunnel: 220 cm clearance, 1200 cm long. Camera should pull in, not clip through the roof.
    block("Tunnel_WallL", (0, 1200, 110), (1200, 40, 220))
    block("Tunnel_WallR", (0, 1500, 110), (1200, 40, 220))
    block("Tunnel_Roof", (0, 1350, 240), (1200, 340, 40))

    # Wall corner for back-against-wall camera checks.
    block("Corner_WallA", (-1500, 1500, 200), (800, 40, 400))
    block("Corner_WallB", (-1900, 1880, 200), (40, 800, 400))

    # 2 m ledge: should be too high for the default jump (JumpZVelocity 520).
    block("Ledge_200cm", (1500, 1500, 100), (400, 400, 200))

    # Pillars to run around (scale feel; spaced like a courtyard colonnade).
    for i in range(6):
        block(f"Pillar_{i}", (-300 + i * 300, -2200, 200), (60, 60, 400))

    start = spawn(unreal.PlayerStart, "PlayerStart", (0, 0, 120))
    start.set_folder_path("Gameplay")


def main():
    if unreal.EditorAssetLibrary.does_asset_exist(MAP_PATH) and not OVERWRITE:
        unreal.log_warning(f"{MAP_PATH} already exists. Set OVERWRITE = True to rebuild it.")
        return

    if not level_subsystem.new_level(MAP_PATH):
        unreal.log_error(f"Could not create level {MAP_PATH}.")
        return

    build_lighting()
    build_greybox()

    if level_subsystem.save_current_level():
        unreal.log(f"Created and saved {MAP_PATH}.")
    else:
        unreal.log_error("Level built but saving failed; save it manually (Ctrl+S).")


main()
