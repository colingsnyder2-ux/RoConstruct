// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}
// Z3 STOPGAP: std::_Allocate<T>(size_t, T*) for the 28-byte pair<const TextureKey, ReferenceCountedPointer<Mesh>> map nodes (0041d500, ICF over
// the Cylinder/Head/PBB/Sphere MeshFactory maps). INFERRED: sizeof(node)==28 from the overflow test div 0x1c; the stand-in type is local.
#include <memory>
struct Z3Node_0041d500 { int a[7]; };
void* z3_use_0041d500(size_t n) { return std::_Allocate(n, (Z3Node_0041d500*)0); }
