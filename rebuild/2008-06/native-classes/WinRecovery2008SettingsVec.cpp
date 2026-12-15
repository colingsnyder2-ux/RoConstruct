// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast /I{headers}/uievent-native
// 004672e0 (146 B, CSettingsDialog unit / DxUserInput helper): returns `in` pushed away from zero by n in each axis.
// cdecl, hidden return pointer in [esp+4], `in` at [esp+8], n at [esp+0xc]; sign() is G3D::sign's float form
// (>0 -> 1, <0 -> -1, else 0; the -1.0f constant lives at 0x81c3b8).
#include <G3D/Vector2.h>

static inline float signf(float x)
{
    return x > 0.0f ? 1.0f : (x < 0.0f ? -1.0f : 0.0f);
}
G3D::Vector2 offsetAwayFromZero(const G3D::Vector2& in, int n)
{
    G3D::Vector2 out = in;
    out.x += signf(in.x) * (float)n;
    out.y += signf(in.y) * (float)n;
    return out;
}
