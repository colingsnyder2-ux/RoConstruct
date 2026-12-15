// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast /I{headers}/../../../tools/rbxgs/Client/App
// EXACT 005df0c0 nc_build 100.00 (was STOPGAP label; server-exact unit roc_mutsearch_005df0c0)
#pragma float_control(precise,off,push)
#include "G3D/CoordinateFrame.h"
namespace G3D { const float CoordinateFrame::zLookDirection = -1; }  // moved from G3DCoordinateFrame.cpp: makes this TU's lookVector COMDAT copy byte-exact (005187f0)
void pan(G3D::CoordinateFrame& frame,float amount){G3D::Vector3 look=frame.lookVector();G3D::Vector3 side(look.z,look.y,-look.x);frame.lookAt(frame.translation+(look+amount * side));}
