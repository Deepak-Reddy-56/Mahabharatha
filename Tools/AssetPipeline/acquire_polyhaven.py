"""Fetch the selected 1K Poly Haven files using publisher sizes and checksums."""

import argparse
import json
import subprocess
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path, PurePosixPath
from urllib.parse import urlsplit

from asset_tool import MIB, digest, inspect_gltf, inspect_texture


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("metadata", type=Path, help="Directory containing the two publisher API snapshots")
    parser.add_argument("workspace", type=Path, help="Project root")
    args = parser.parse_args()
    root = args.workspace / "ExternalAssets"
    ground, boulder = "dry_ground_rocks", "boulder_01"
    ground_data = json.loads((args.metadata / f"{ground}.source").read_text(encoding="utf-8"))
    boulder_data = json.loads((args.metadata / f"{boulder}.source").read_text(encoding="utf-8"))
    model = boulder_data["gltf"]["1k"]["gltf"]
    textures = [ground_data[key]["1k"]["png"] for key in ("Diffuse", "arm", "nor_dx")]
    files = [(ground, Path(urlsplit(item["url"]).path).name, item) for item in textures]
    files.extend((boulder, name, item) for name, item in model["include"].items())
    files.append((boulder, f"{boulder}_1k.gltf", model))
    pending = []
    for asset, name, item in files:
        relative = PurePosixPath(name)
        url = urlsplit(item["url"])
        if relative.is_absolute() or ".." in relative.parts or ":" in name or "\\" in name:
            raise ValueError(f"Unsafe filename {name}")
        if url.scheme != "https" or url.netloc != "dl.polyhaven.org" or item["size"] <= 0:
            raise ValueError(f"Unexpected publisher metadata for {name}")
        destination = root / "Downloads" / asset / relative
        if destination.is_file():
            if destination.stat().st_size != item["size"] or digest(destination, "md5") != item["md5"]:
                raise ValueError(f"Existing file fails verification: {destination}")
        else:
            pending.append((destination, item))
    extra = sum(item["size"] for _, item in pending)
    existing = sum(path.stat().st_size for path in (root / "Downloads").rglob("*") if path.is_file())
    working = sum(path.stat().st_size for path in root.rglob("*") if path.is_file())
    if existing + extra > 250 * MIB or working + extra > 1024 * MIB:
        raise ValueError("Acquisition exceeds the workspace asset budget")
    print(f"Publisher sizes verified for {len(files)} files. Pending: {extra} bytes.", flush=True)
    def fetch(entry):
        destination, item = entry
        destination.parent.mkdir(parents=True, exist_ok=True)
        temporary = destination.with_suffix(destination.suffix + ".part")
        try:
            subprocess.run([
                "curl.exe", "--fail", "--silent", "--show-error", "--proto", "=https",
                "--max-time", "360", "--max-filesize", str(item["size"]),
                "--output", str(temporary), item["url"],
            ], check=True)
            if temporary.stat().st_size != item["size"] or digest(temporary, "md5") != item["md5"]:
                raise ValueError(f"Publisher checksum or size mismatch for {destination}")
            temporary.rename(destination)
        finally:
            temporary.unlink(missing_ok=True)

    with ThreadPoolExecutor(max_workers=4) as pool:
        list(pool.map(fetch, pending))
    for asset in (ground, boulder):
        records = []
        for file_asset, name, item in files:
            if file_asset != asset:
                continue
            path = root / "Downloads" / asset / name
            inspection = None
            if path.suffix == ".gltf":
                inspection = inspect_gltf(path)
            elif path.suffix in {".png", ".jpg"}:
                inspection = inspect_texture(path)
            records.append({
                "file": name, "url": item["url"], "bytes": item["size"],
                "publisher_md5": item["md5"], "sha256": digest(path), "inspection": inspection,
            })
        record = {
            "source": f"https://polyhaven.com/a/{asset}", "metadata": f"https://api.polyhaven.com/files/{asset}",
            "license": "CC0-1.0", "license_evidence": "https://polyhaven.com/license", "files": records,
        }
        (root / "LicenseRecords" / f"{asset}.json").write_text(
            json.dumps(record, indent=2) + "\n", encoding="utf-8",
        )


if __name__ == "__main__":
    main()
