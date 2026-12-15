// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/part-embedded
#undef _RELEASEASSERT
#define NATIVE_PRIMITIVE_NATIVE_BODY
#include "v8world/Primitive.h"
#include "v8world/Contact2008.h"
#include "v8world/Joints2008.h"

namespace RBX {

// 005e7ae0 (INFERRED name, see Primitive2008.h): joints.edges[i] (data at +0x38), cast to Joint.
Joint* Primitive::getJoint(int i) const
{
    return rbx_static_cast<Joint*>(joints.edges[i]);
}

}
