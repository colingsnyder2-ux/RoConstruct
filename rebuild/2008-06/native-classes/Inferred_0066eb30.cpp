// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /I{headers} /I{headers}/../../../tools/rbxgs/Client/App/include
// INFERRED: RBX::Velocity::sub_0066eb30 (placeholder name for 0066eb30 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "util/Velocity.h"

namespace RBX {

Velocity& Velocity::sub_0066eb30(const G3D::Vector3& _linear)
{
	linear = _linear;
	rotational = G3D::Vector3::zero();
	return *this;
}

}
