"""Inspect a model or export its complete scene to a new FBX from Blender."""

import argparse
import json
import sys
from pathlib import Path

import bpy


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("source", type=Path)
    parser.add_argument("--output", type=Path, required=True, help="Inspection JSON")
    parser.add_argument("--fbx", type=Path, help="Optional new FBX path")
    args = parser.parse_args(sys.argv[sys.argv.index("--") + 1:])
    for destination in (args.output, args.fbx):
        if destination and destination.exists():
            raise ValueError(f"Output already exists: {destination}")
    source = args.source.resolve(strict=True)
    bpy.ops.wm.read_factory_settings(use_empty=True)
    extension = source.suffix.lower()
    if extension == ".blend":
        bpy.ops.wm.open_mainfile(filepath=str(source), load_ui=False, use_scripts=False)
    else:
        importers = {
            ".fbx": bpy.ops.import_scene.fbx, ".glb": bpy.ops.import_scene.gltf,
            ".gltf": bpy.ops.import_scene.gltf, ".obj": bpy.ops.wm.obj_import,
        }
        if extension not in importers:
            raise ValueError(f"Unsupported model format: {extension}")
        result = importers[extension](filepath=str(source))
        if "FINISHED" not in result:
            raise RuntimeError(f"Import failed: {result}")
    scene = bpy.context.scene
    meshes = []
    for obj in scene.objects:
        if obj.type != "MESH":
            continue
        obj.data.calc_loop_triangles()
        meshes.append({
            "name": obj.name, "vertices": len(obj.data.vertices),
            "triangles": len(obj.data.loop_triangles), "dimensions": list(obj.dimensions),
            "world_matrix": [list(row) for row in obj.matrix_world],
            "materials": [slot.material.name if slot.material else None for slot in obj.material_slots],
            "uv_layers": [uv.name for uv in obj.data.uv_layers],
            "armature": obj.find_armature().name if obj.find_armature() else None,
        })
    record = {
        "source": str(source), "blender_version": bpy.app.version_string,
        "unit_system": scene.unit_settings.system, "meters_per_unit": scene.unit_settings.scale_length,
        "meshes": meshes,
        "rigs": [{"name": obj.name, "bones": len(obj.data.bones)} for obj in scene.objects if obj.type == "ARMATURE"],
        "actions": [{"name": action.name, "frame_range": list(action.frame_range)} for action in bpy.data.actions],
        "images": [
            {"name": img.name, "path": img.filepath, "size": list(img.size), "color_space": img.colorspace_settings.name}
            for img in bpy.data.images
        ],
    }
    if args.fbx:
        result = bpy.ops.export_scene.fbx(
            filepath=str(args.fbx.resolve()), object_types={"EMPTY", "MESH", "ARMATURE"},
            axis_forward="-Y", axis_up="Z", apply_unit_scale=True, add_leaf_bones=False,
        )
        if "FINISHED" not in result:
            raise RuntimeError(f"FBX export failed: {result}")
    with args.output.open("x", encoding="utf-8") as output:
        json.dump(record, output, indent=2)
        output.write("\n")


if __name__ == "__main__":
    main()
