// native-flags: /O2 /Ob2 /GS- /EHsc /MD /DWIN32 /DNDEBUG /D_LIB /I{headers}/../../../tools/libs/wildmagic-2/Approximation /I{headers}/../../../tools/libs/wildmagic-2/Containment /I{headers}/../../../tools/libs/wildmagic-2/Curves /I{headers}/../../../tools/libs/wildmagic-2/Distance /I{headers}/../../../tools/libs/wildmagic-2/Geometry /I{headers}/../../../tools/libs/wildmagic-2/Graphics /I{headers}/../../../tools/libs/wildmagic-2/ImageAnalysis /I{headers}/../../../tools/libs/wildmagic-2/Interpolation /I{headers}/../../../tools/libs/wildmagic-2/Intersection /I{headers}/../../../tools/libs/wildmagic-2/Math /I{headers}/../../../tools/libs/wildmagic-2/Meshes /I{headers}/../../../tools/libs/wildmagic-2/Numerics /I{headers}/../../../tools/libs/wildmagic-2/RationalArithmetic /I{headers}/../../../tools/libs/wildmagic-2/Surfaces /I{headers}/../../../tools/libs/wildmagic-2/System /I{headers}/../../../tools/libs/wildmagic-2/Tessellation
// n21: explicit instantiation of std::_Destroy_range for
// Wml::ConvexClipper<float>::Face (exe 0x00545f10). The referencing TU
// (UnclassifiedMiscAQ) generates the struct/2-arg mangling; canonical.rsp
// alternatename maps it to this VS2005 single-arg form (mirrors Edge line).
#include <memory>
#include "WmlConvexClipper.h"

template void std::_Destroy_range<std::allocator<Wml::ConvexClipper<float>::Face> >(
    Wml::ConvexClipper<float>::Face*, Wml::ConvexClipper<float>::Face*,
    std::allocator<Wml::ConvexClipper<float>::Face>&);
