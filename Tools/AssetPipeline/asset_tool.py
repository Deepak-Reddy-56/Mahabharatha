"""Inventory and verify third-party files without executing or extracting them."""

import argparse
import hashlib
import json
import re
import stat
import struct
import zipfile
from pathlib import Path, PureWindowsPath

MIB = 1024**2
DATA_EXTENSIONS = {
    ".bin", ".blend", ".fbx", ".glb", ".gltf", ".obj", ".mtl",
    ".jpg", ".jpeg", ".png", ".tga", ".exr", ".webp", ".wav", ".ogg",
    ".md", ".txt", ".pdf",
}


def digest(path, algorithm="sha256"):
    with path.open("rb") as stream:
        return hashlib.file_digest(stream, algorithm).hexdigest()


def inspect_zip(path):
    total = 0
    names = set()
    members = []
    with zipfile.ZipFile(path) as archive:
        for entry in archive.infolist():
            name = PureWindowsPath(entry.filename)
            mode = stat.S_IFMT(entry.external_attr >> 16)
            parts = entry.filename.replace("\\", "/").rstrip("/").split("/")
            if (
                name.anchor or any(
                    not part or part in {".", ".."} or part.endswith((" ", "."))
                    or PureWindowsPath(part).is_reserved()
                    or re.search(r'[<>:"|?*\x00-\x1f]', part)
                    for part in parts
                )
                or mode not in {0, stat.S_IFDIR, stat.S_IFREG}
                or entry.flag_bits & 1
            ):
                raise ValueError(f"Unsafe or encrypted archive member: {entry.filename!r}")
            key = "/".join(parts).casefold()
            if key in names:
                raise ValueError(f"Duplicate archive member: {entry.filename!r}")
            names.add(key)
            total += entry.file_size
            if total > 1024 * MIB:
                raise ValueError("Expanded archive exceeds 1 GiB")
            members.append({
                "path": entry.filename,
                "bytes": entry.file_size,
                "data_candidate": not entry.is_dir() and name.suffix.lower() in DATA_EXTENSIONS,
            })
    return {"expanded_bytes": total, "members": members}


def inspect_gltf(path):
    if path.suffix.lower() == ".glb":
        with path.open("rb") as stream:
            magic, version, length, chunk_length, chunk_type = struct.unpack("<4sIIII", stream.read(20))
            if (magic, version, length, chunk_type) != (b"glTF", 2, path.stat().st_size, 0x4E4F534A):
                raise ValueError("Invalid GLB header")
            if chunk_length > min(length - 20, 32 * MIB):
                raise ValueError("Invalid or oversized GLB JSON chunk")
            model = json.loads(stream.read(chunk_length))
    else:
        model = json.loads(path.read_text(encoding="utf-8"))
    accessors = model.get("accessors", [])
    primitives = []
    for mesh in model.get("meshes", []):
        for primitive in mesh["primitives"]:
            position = accessors[primitive["attributes"]["POSITION"]]
            count = accessors[primitive["indices"]]["count"] if "indices" in primitive else position["count"]
            mode = primitive.get("mode", 4)
            primitives.append({
                "mesh": mesh.get("name"), "vertices": position["count"],
                "triangles": count // 3 if mode == 4 else max(count - 2, 0) if mode in {5, 6} else 0,
                "position_min": position.get("min"), "position_max": position.get("max"),
                "material": primitive.get("material"),
            })
    return {
        "primitives": primitives,
        "materials": model.get("materials", []),
        "images": model.get("images", []),
        "buffers": model.get("buffers", []),
        "skins": [len(skin["joints"]) for skin in model.get("skins", [])],
        "animations": [clip.get("name") for clip in model.get("animations", [])],
    }


def inspect_obj(path):
    vertices = []
    triangles = 0
    materials = set()
    libraries = set()
    uv_count = 0
    with path.open(encoding="utf-8-sig") as stream:
        for line in stream:
            tokens = line.partition("#")[0].split()
            if not tokens:
                continue
            kind, *values = tokens
            if kind == "v":
                if len(values) < 3:
                    raise ValueError("OBJ position has fewer than three coordinates")
                vertices.append(tuple(map(float, values[:3])))
            elif kind == "vt":
                uv_count += 1
            elif kind == "f":
                if len(values) < 3:
                    raise ValueError("OBJ face has fewer than three vertices")
                triangles += len(values) - 2
            elif kind == "usemtl":
                materials.add(" ".join(values))
            elif kind == "mtllib":
                libraries.update(values)
    coordinates = list(zip(*vertices))
    return {
        "vertices": len(vertices), "triangles_after_triangulation": triangles,
        "position_min": [min(axis) for axis in coordinates],
        "position_max": [max(axis) for axis in coordinates],
        "uv_coordinates": uv_count, "materials": sorted(materials), "material_libraries": sorted(libraries),
    }


def inspect_texture(path):
    with path.open("rb") as stream:
        if path.suffix.lower() == ".png":
            signature, length, kind, width, height = struct.unpack(">8sI4sII", stream.read(24))
            if (signature, length, kind) != (b"\x89PNG\r\n\x1a\n", 13, b"IHDR"):
                raise ValueError("Invalid PNG header")
            return {"width": width, "height": height}
        if stream.read(2) != b"\xff\xd8":
            raise ValueError("Invalid JPEG signature")
        sof = {0xC0, 0xC1, 0xC2, 0xC3, 0xC5, 0xC6, 0xC7, 0xC9, 0xCA, 0xCB, 0xCD, 0xCE, 0xCF}
        while stream.read(1) == b"\xff":
            marker = stream.read(1)
            while marker == b"\xff":
                marker = stream.read(1)
            if not marker or marker in {b"\xda", b"\xd9"}:
                break
            size = struct.unpack(">H", stream.read(2))[0]
            if size < 2:
                raise ValueError("Invalid JPEG segment")
            if marker[0] in sof and size >= 7:
                bits, height, width = struct.unpack(">BHH", stream.read(5))
                return {"width": width, "height": height, "bits_per_component": bits}
            stream.seek(size - 2, 1)
    raise ValueError("JPEG frame header missing")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("file", type=Path)
    parser.add_argument("--expect-sha256")
    parser.add_argument("--source")
    parser.add_argument("--download-url")
    parser.add_argument("--license")
    parser.add_argument("--output", type=Path)
    args = parser.parse_args()
    path = args.file
    try:
        sha256 = digest(path)
        if args.expect_sha256 and sha256 != args.expect_sha256.casefold():
            raise ValueError("SHA-256 mismatch")
        inspectors = {
            ".zip": inspect_zip, ".gltf": inspect_gltf, ".glb": inspect_gltf, ".obj": inspect_obj,
            ".jpg": inspect_texture, ".jpeg": inspect_texture, ".png": inspect_texture,
        }
        inspect = inspectors.get(path.suffix.lower())
        record = {
            "file": path.name, "bytes": path.stat().st_size, "sha256": sha256,
            "source": args.source, "download_url": args.download_url, "license": args.license,
            "inspection": inspect(path) if inspect else None,
        }
        output = json.dumps(record, indent=2) + "\n"
        if args.output:
            args.output.write_text(output, encoding="utf-8")
        else:
            print(output, end="")
    except (OSError, ValueError, KeyError, IndexError, TypeError, struct.error, zipfile.BadZipFile) as error:
        parser.exit(1, f"{error}\n")


if __name__ == "__main__":
    main()
