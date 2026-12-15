// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
#include <windows.h>

// INFERRED: globals at 0x97e8f8 / 0x97e8fc, names from address
extern "C" void* g_0097e8f8;
extern "C" void* g_0097e8fc;

extern "C" char fn_006f9900[]; // INFERRED: hook procedure address, only its address is used

extern "C" void __cdecl fn_006fa0d0(void* target)
{
    if (target != 0)
    {
        if (g_0097e8f8 == 0)
        {
            unsigned long tid = GetCurrentThreadId();
            g_0097e8f8 = (void*)SetWindowsHookExA(7, (HOOKPROC)&fn_006f9900, 0, tid);
            g_0097e8fc = target;
            return;
        }
    }
    else
    {
        if (g_0097e8f8 != 0)
        {
            UnhookWindowsHookEx((HHOOK)g_0097e8f8);
            g_0097e8f8 = 0;
        }
    }
    g_0097e8fc = target;
}
