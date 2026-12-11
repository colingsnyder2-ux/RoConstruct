// =============================================================================
// Surfaces__AutoRecover_005ee310.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/Surfaces__AutoRecover_005ee310.cpp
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

// INFERRED: EnumPropDescriptor::getIndexValue analog; ecx=self (+0x1c getset ptr), 1 stack arg (object).

typedef unsigned int (__thiscall* Local_005ee310_GetFn)(void*, void*);
extern "C" void __cdecl fn_005ed690();
extern "C" int g_0097b120;
extern "C" void __cdecl fn_00557330(void (__cdecl*)(), int*);
extern "C" char* __cdecl fn_005ed630();
extern "C" __declspec(dllimport) void __cdecl _invalid_parameter_noinfo();

extern "C" int __fastcall fn_005ee310(void* self, int unusedEdx, void* object)
{
    void* source = *reinterpret_cast<void**>(reinterpret_cast<char*>(self) + 0x1c);
    unsigned int index = (*reinterpret_cast<Local_005ee310_GetFn**>(source))[2](source, object);
    fn_00557330(fn_005ed690, &g_0097b120);
    char* table = fn_005ed630();

    if (index < static_cast<unsigned int>(*reinterpret_cast<int* volatile*>(table + 0xe0) - *reinterpret_cast<int**>(table + 0xdc))) {
        if (index >= static_cast<unsigned int>(*reinterpret_cast<int* volatile*>(table + 0xe0) - *reinterpret_cast<int**>(table + 0xdc)))
            _invalid_parameter_noinfo();
        return (*reinterpret_cast<int**>(table + 0xdc))[index];
    }

    return -1;
}
