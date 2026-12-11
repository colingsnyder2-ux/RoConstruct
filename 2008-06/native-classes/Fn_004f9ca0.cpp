// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast
// 004f9ca0 hand-written: LevelBuilder::buildFace<RBX::NORM_Y_NEG,TorsoBuilder> explicit instantiation as its own unit (flags/includes of ViewNewTorsoMesh.cpp)
#include "ViewNew/TorsoMesh.h"
#include "ViewNew/QuadVolumeFace.h"

template void RBX::ViewNew::LevelBuilder::buildFace<RBX::NORM_Y_NEG,RBX::ViewNew::TorsoBuilder>(RBX::ViewNew::TorsoBuilder,G3D::Rect2D,float,G3D::Vector2,G3D::Vector2,int,G3D::Vector2int16);
