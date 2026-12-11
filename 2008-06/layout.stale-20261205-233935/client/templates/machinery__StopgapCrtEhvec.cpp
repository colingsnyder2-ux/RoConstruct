// =============================================================================
// machinery__StopgapCrtEhvec.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/templates/machinery__StopgapCrtEhvec.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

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
