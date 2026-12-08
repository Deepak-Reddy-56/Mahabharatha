"""List locally acquired GLB animation names and durations without importing assets.

Run with Python 3: python Tools/AssetPipeline/inventory_combat_clips.py
This is a read-only inspection; no downloads or asset modifications.
"""
import json
import struct
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
MAX_JSON = 32 * 1024 * 1024


def inspect(path):
    with path.open("rb") as stream:
        magic, version, size = struct.unpack("<4sII", stream.read(12))
        if magic != b"glTF" or version != 2 or size != path.stat().st_size:
            raise ValueError("Invalid GLB header")
        length, kind = struct.unpack("<I4s", stream.read(8))
        if kind != b"JSON" or length > MAX_JSON or length > size - 20:
            raise ValueError("Invalid JSON chunk")
        model = json.loads(stream.read(length))
    accessors = model.get("accessors", [])
    for clip in model.get("animations", []):
        duration = 0.0
        for sampler in clip.get("samplers", []):
            bounds = accessors[sampler["input"]].get("max", [])
            if bounds:
                duration = max(duration, float(bounds[0]))
        yield clip.get("name", "(unnamed)"), duration


def main():
    files = sorted((ROOT / "ExternalAssets" / "Raw").rglob("*.glb"))
    if not files:
        raise SystemExit("No local GLBs under ExternalAssets/Raw")
    for path in files:
        print(path.relative_to(ROOT))
        try:
            for name, duration in inspect(path):
                print(f"  {name}: {duration:.3f} s")
        except (ValueError, OSError, KeyError, IndexError, struct.error) as error:
            print(f"  Inspection failed: {error}")


if __name__ == "__main__":
    main()
