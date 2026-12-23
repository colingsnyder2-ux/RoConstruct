// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8tree/Service.h"

// INFERRED: RBX::ServiceProvider::newIndex() is a static member (SAIXZ, no this), so a plain cdecl extern stands in for it.

// INFERRED: function-local static initialized once with ServiceProvider::newIndex()
extern "C" unsigned int fn_00455ea0()
{
    static unsigned int value = (unsigned int)RBX::ServiceProvider::newIndex();
    return value;
}
