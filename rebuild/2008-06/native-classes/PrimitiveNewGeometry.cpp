// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast /D_AFXDLL /DNDEBUG /D_MBCS
#include "v8world/Contact2008.h"
#include "v8world/Primitive2008.h"
#include "v8world/Ball2008.h"
#include "v8world/Block2008.h"

namespace RBX {

// 005e7d80
Geometry* Primitive::newGeometry(Geometry::GeometryType geometryType)
{
    switch (geometryType) {
    case Geometry::GEOMETRY_BALL:
        return new Ball();
    case Geometry::GEOMETRY_BLOCK:
        return new Block();
    default:
        return Geometry::nullGeometry();
    }
}

}
