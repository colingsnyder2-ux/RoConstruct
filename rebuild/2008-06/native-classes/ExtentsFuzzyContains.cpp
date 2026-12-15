// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS /fp:fast /I{headers}
// RBX::Extents::fuzzyContains (inline in the original, 2008 util/Extents.h): defined out of line here so the link no longer pulls
// the unplaced lib member 0060d2d0.obj (its toy G3D::Ray::dummy vtable ref was an unresolved live undef). Body from src/2008-06/0060d2d0.cpp.
#include "util/Extents.h"
namespace RBX {
bool Extents::fuzzyContains(const G3D::Vector3& point, float slop) const
{
    return low.x - slop <= point.x && low.y - slop <= point.y && low.z - slop <= point.z && point.x <= high.x + slop &&
           point.y <= high.y + slop && point.z <= slop + high.z;
}
}
