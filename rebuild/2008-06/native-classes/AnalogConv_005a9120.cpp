// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL
// 005a9120 ?getThreadCount@ScriptContext@RBX@@QBEIXZ: mechanical analog rewrite (analog_convert2.py), byte-proved standalone
#include "script/ScriptContext.h"
unsigned int RBX::ScriptContext::getThreadCount() const
{
    void* p = globalState;
    if (p != 0) {
        return **(int**)((char*)p - 0xc);
    }
    return 0;
}
