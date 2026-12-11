// native-flags: /O1 /GS /EHsc /MD /D_MBCS
// STOPGAP 006a15fd: CRT __ArrayUnwind (static CRT of the exe; source is the stock CRT ehvecdtr.cpp). STOPGAP marker: only fills undefined names, real CRT wins if the link has it.
#include <windows.h>
__declspec(noreturn) void __cdecl terminate(void); // static-CRT terminate (global ?terminate@@YAXXZ), called directly (E8) in the exe
static int __cdecl ArrayUnwindFilter(EXCEPTION_POINTERS* pExPtrs)
{
    EXCEPTION_RECORD* volatile pExcept = pExPtrs->ExceptionRecord;
    switch (pExcept->ExceptionCode) {
    case 0xE06D7363:
        terminate();
    default:
        return EXCEPTION_CONTINUE_SEARCH;
    }
}
void __stdcall __ArrayUnwind(void* ptr, size_t size, int count, void (__thiscall* pDtor)(void*))
{
    __try {
        while (--count >= 0) {
            ptr = (char*)ptr - size;
            (*pDtor)(ptr);
        }
    } __except (ArrayUnwindFilter(GetExceptionInformation())) {
    }
}
