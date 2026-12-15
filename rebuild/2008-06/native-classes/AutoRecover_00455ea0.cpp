// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS
#include "v8tree/Service.h"

// INFERRED: RBX::ServiceProvider::newIndex() is a static member (SAIXZ, no this), so a plain cdecl extern stands in for it.
// The header 'v8datamodel/ServiceProvider.h' does not exist in native-headers, so I declare it directly.

// INFERRED: function-local static initialized once with ServiceProvider::newIndex()
extern "C" unsigned int fn_00455ea0()
{
    static unsigned int value = (unsigned int)RBX::ServiceProvider::newIndex();
    return value;
}
