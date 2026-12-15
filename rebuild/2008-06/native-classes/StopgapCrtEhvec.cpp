// native-flags: /O1 /GS /EHsc /MD /D_MBCS
// STOPGAP CRT helpers of the exe's static CRT (stock ehvecctr.cpp): 006a1598 `eh vector constructor iterator` (__ehvec_ctor) and 006a1bb6 `eh vector copy constructor iterator`.
// STOPGAP marker: only fills undefined names (real CRT lib wins if present). Names ??_L / ??__C are compiler special names: aliased in one-build-native-aliases.json.
void __stdcall __ArrayUnwind(void* ptr, size_t size, int count, void (__thiscall* pDtor)(void*));
void __stdcall ehvec_ctor_006a1598(void* ptr, size_t size, int count, void (__thiscall* pCtor)(void*), void (__thiscall* pDtor)(void*))
{
    int success = 0;
    int i;
    __try {
        for (i = 0; i < count; i++) {
            (*pCtor)(ptr);
            ptr = (char*)ptr + size;
        }
        success = 1;
    } __finally {
        if (!success)
            __ArrayUnwind(ptr, size, i, pDtor);
    }
}
void __stdcall ehvec_copy_ctor_006a1bb6(void* dst, void* src, size_t size, int count, void (__thiscall* pCopy)(void*, void*), void (__thiscall* pDtor)(void*))
{
    int success = 0;
    int i;
    __try {
        for (i = 0; i < count; i++) {
            (*pCopy)(dst, src);
            dst = (char*)dst + size;
            src = (char*)src + size;
        }
        success = 1;
    } __finally {
        if (!success)
            __ArrayUnwind(dst, size, i, pDtor);
    }
}
