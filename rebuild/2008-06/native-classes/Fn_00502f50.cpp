// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS
// 00502f50 public: void __thiscall G3D::Array<class G3D::Vector3>::append(class G3D::Vector3 const &) as its own unit (template mode, extract_fn.py; includes from Mesh.cpp), no afx prelude.
#include "ViewNew/RenderBaseMesh.h"

template void G3D::Array<G3D::Vector3>::append(G3D::Vector3 const &);
