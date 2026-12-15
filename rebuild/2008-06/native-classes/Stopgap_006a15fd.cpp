// STOPGAP: functional rewrite from disassembly, not exact
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// 006a15fd is the CRT ehvecdtr.obj array-unwind helper (_array_unwind@16): destroy `count` elements
// walking backwards by `size`, and terminate() if a destructor throws a C++ exception.
#include <exception>

extern "C" void __stdcall array_unwind(char* ptr, unsigned size, int count, void (__thiscall* dtor)(void*)) {
    try {
        while (--count >= 0) {
            ptr -= size;
            dtor(ptr);
        }
    } catch (...) {
        std::terminate();
    }
}
