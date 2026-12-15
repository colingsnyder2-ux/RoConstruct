// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// INFERRED: function-local static of ServiceProvider::newIndex() result; guard bit 0 at 0x97145c, value at 0x971458.
#include "v8tree/Service.h"

extern "C" unsigned int fn_004ab470() {
    static unsigned int value = (unsigned int)RBX::ServiceProvider::newIndex();
    return value;
}
