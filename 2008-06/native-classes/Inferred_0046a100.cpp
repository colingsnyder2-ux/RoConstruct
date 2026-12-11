// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /I{headers} /I{headers}/../../../tools/rbxgs/Client/App/include
// INFERRED: sub_0046a100 (placeholder name for 0046a100 from the identity tier; body byte-proved by the placeholder lane, includes as the lane resolved them)
#include "util/Name.h"
#include <G3D/Vector2.h>

// INFERRED: signature spelled as DxUserInput.h declares it (callers 00467f10..: input, output, last, size); the four cdecl stack
// dwords are identical to the former (int, int, int, int) spelling, only the decorated name differed (one-build link: unresolved).
void __cdecl sub_0046a010(const G3D::Vector2& a, G3D::Vector2& b, G3D::Vector2& c, const G3D::Vector2& d, int n, float f); // 0046a010 (Inferred_0046a010.cpp)

void __cdecl sub_0046a100(const G3D::Vector2& a, G3D::Vector2& b, G3D::Vector2& c, const G3D::Vector2& d)
{
    sub_0046a010(a, b, c, d, 6, 0.0f);
}
