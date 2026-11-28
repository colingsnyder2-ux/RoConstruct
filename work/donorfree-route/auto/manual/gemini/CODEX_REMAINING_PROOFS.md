# Remaining AutoRecover targets

All 12 targets have local exact matches, covering 11,840 bytes. The checker required every original relocation offset to be present in the object and compared the bodies with relocations masked. The audit verified the recorded object hashes, available source hashes, and absence of reported data errors. Eleven native C++ symbols have external definitions. The zlib helper has static linkage inside its original translation unit.

| Target | Bytes | Provider and proof |
| --- | ---: | --- |
| `00543670` | 2,004 | Scene manager's weak-pointer set, [native tree erase](remaining_proofs/SceneManagerAggregating2008.json) |
| `00544780` | 2,004 | Scene manager's bucket map, [native tree erase](remaining_proofs/SceneManagerAggregating2008.json) |
| `0054aed0` | 410 | [G3D Array template draft](remaining_proofs/render_array_append.cpp), [two-element append proof](remaining_proofs/render_array_append.json) |
| `0054b520` | 2,004 | Submesh-name map, [native tree erase](remaining_proofs/RenderBaseMeshLifetime2008.json) |
| `0054e6b0` | 1,142 | Submesh-name map, [native tree insertion](remaining_proofs/RenderBaseMeshLifetime2008.json) |
| `0054f3f0` | 1,142 | Vertex-index map, [native tree insertion](remaining_proofs/render_unsigned_map.json) |
| `005500a0` | 2,004 | Vertex-index map, [native tree erase](remaining_proofs/render_unsigned_map.json) |
| `00550f60` | 45 | Submesh-name map, [native pair copy constructor](remaining_proofs/RenderBaseMeshLifetime2008.json) |
| `005cdbf0` | 216 | [`RBX::Camera::~Camera`](remaining_proofs/Camera.json) at its actual entry |
| `005ce480` | 598 | [`Camera::setImageServerViewNoLerp`](remaining_proofs/Camera.json) with the existing Camera build flags |
| `0068b6a0` | 38 | [Ogre visitor deleting destructor](remaining_proofs/OgreRbxSceneManager.json), compiled as `??_G` |
| `007a8290` | 233 | [`_updatewindow` in the existing zlib 1.2.3 WinAPI object](remaining_proofs/zlib_17822.json) |

The native tree instantiations reproduce the erase prologue and stack frame directly. The [vertex-index template draft](remaining_proofs/render_unsigned_map.cpp) uses the unsigned key and value from `RenderBaseMeshLevelSubMesh.cpp`'s `Mesh::Level::makeSWSubMesh` reconstruction. An unsigned-key, signed-value instantiation also reproduced both masked bodies, so the bodies alone cannot prove the mapped type.

The ordinary zlib 1.2.3 object scored 93.10% for `007a8290`. The WinAPI object's original translation-unit context reproduced the register calling convention. This pass rechecked the existing WinAPI object. The earlier module report lists the address as owned and shows a successful compression round-trip.

These are local function-body proofs. Provider selection, runtime integration, and server credit require their own checks. The watchdog log reports the lease service healthy at 22:00:34 ET, while this Codex session still cannot reach it. Shared source files and the owner ledger were preserved.
