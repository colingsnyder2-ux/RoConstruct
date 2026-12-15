// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast /I{headers}/g3d-image-2008
// 2008-06 native 0050d3c0 (inactive), g3dcpp/gimage.cpp unit: per-channel lerp of two packed Color4uint8 values,
// result returned through a hidden pointer (Color4uint8 has constructors), a/b by value, t on the stack. The first term is
// truncated through _ftol (006a17f0), the sum through an inline fistp with the truncating control word.
// INFERRED: name, free-function form and the (a * t) + (b * (1 - t)) arithmetic come from the disassembly only; no
// upstream g3d-6.09 counterpart (Roblox edit).
#include "G3D/platform.h"
#include "G3D/Color4uint8.h"

namespace G3D {

Color4uint8 lerp(Color4uint8 a, Color4uint8 b, float t) {
    float s = 1.0f - t;
    return Color4uint8(
        (uint8)((int)(a.r * t) + b.r * s),
        (uint8)((int)(a.g * t) + b.g * s),
        (uint8)((int)(a.b * t) + b.b * s),
        (uint8)((int)(a.a * t) + b.a * s));
}

}
