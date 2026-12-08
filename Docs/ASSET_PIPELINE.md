# Asset Pipeline

Keep third-party files in `ExternalAssets` on D:. The acquisition ceiling is 250 MiB, the total working ceiling is 1 GiB, and spending is zero. Include downloads, extracted files, intermediate exports and rejected files when calculating working storage.

| Directory | Contents |
| --- | --- |
| Downloads | Original downloads and supplier dependencies |
| LicenseRecords | Supplier links, dated terms evidence, checksums and technical reports |
| Raw | Selected data files extracted after archive inspection |
| Processed | Blender exports, texture fixes and other derived files |
| Approved | Reviewed import inputs |
| Rejected | Local files retained for review |

1. Confirm the exact edition, publisher terms, byte size and commercial eligibility. Save the source URL, download URL, terms evidence and SHA-256. For Poly Haven, use the publisher API size and MD5 as an additional transfer check.
2. Inspect ZIP entries with `python Tools/AssetPipeline/asset_tool.py <archive.zip> --expect-sha256 <hash>`. Review the member list and expanded size against remaining space. Extract only selected data members into a new Raw directory. Leave scripts and executables in the archive.
3. Use the same tool for GLB/glTF mesh, material, skin and action metadata, OBJ geometry and material assignment, and PNG/JPEG dimensions. Supply `--source`, `--download-url`, `--license`, and `--output` to record a file. These checks leave rendering, transforms and animation quality for Blender and Unreal review.
4. With Blender available, run the inspection below. Review geometry, pivots, orientation, material assignments, texture color space, rig and animation range. Confirm glTF dependencies are local and included before opening a model.
5. Review a 1 m cube round trip before applying the FBX preset to production files. Reuse materials and simple collision. Keep rigged geometry intact. In Unreal, assign sRGB to diffuse textures and linear sampling to ARM and normal maps. Use IK Rig and IK Retargeter to verify sample clips on Manny before considering animation integration.
6. Promote reviewed inputs into Approved, then import into the appropriate `Content` folder and update the CSV. Keep dated licence proof with the asset record.

```powershell
& $blender --background --factory-startup --disable-autoexec --python-exit-code 1 --python Tools/Blender/inspect_export.py -- <model.gltf> --output <inspection.json> --fbx <new-export.fbx>
```

Omit `--fbx` for inspection only. The optional FBX preserves meshes, rigs and actions and applies no decimation. Keep texture sources available to Unreal separately.
