// StdAllocate_int.cpp
// Part of the C runtime.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)

#include <xmemory>

// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
template int* std::_Allocate<int>(unsigned int, int*);
