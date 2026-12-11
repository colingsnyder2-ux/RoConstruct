// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS
// 00576f90 G3D::Array<G3D::Vector4>::operator= (explicit class-member instantiation; the header body is the original:
// resize(other.num) with default shrinkIfNecessary=true -> 0048a7c0, then per-element copy). Sibling of L1_ArrayVector4.cpp.
// AutoRecover_00576f90.cpp specializes it as inline, which is never emitted; this unit makes the symbol real.
#include <G3D/Array.h>
#include <G3D/Vector4.h>
template G3D::Array<G3D::Vector4>& G3D::Array<G3D::Vector4>::operator=(const G3D::Array<G3D::Vector4>&);
