// n21: explicit instantiation of std::_Destroy_range for
// Wml::ConvexClipper<float>::Face (exe 0x00545f10). The referencing TU
// (UnclassifiedMiscAQ) generates the struct/2-arg mangling; canonical.rsp
// alternatename maps it to this VS2005 single-arg form (mirrors Edge line).
#include <memory>
#include "WmlConvexClipper.h"

template void std::_Destroy_range<std::allocator<Wml::ConvexClipper<float>::Face> >(
    Wml::ConvexClipper<float>::Face*, Wml::ConvexClipper<float>::Face*,
    std::allocator<Wml::ConvexClipper<float>::Face>&);
