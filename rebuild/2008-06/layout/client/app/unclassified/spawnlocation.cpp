// =============================================================================
// AutoRecover_005d2410.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_005d2410.cpp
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

extern "C" char g_0083bcac[];
extern "C" char g_0083bcbc[];
extern "C" char g_0083bccc[];
extern "C" char g_0083bcdc[];
extern "C" char g_0083bcec[];
extern "C" char g_0083bcfc[];
extern "C" char g_0083bd0c[];
extern "C" char g_0083bd14[];
extern "C" char g_0083bd1c[];
extern "C" char g_0083bd2c[];

// INFERRED: 1-arg __thiscall helpers take ecx only (no edx use).
extern "C" void __fastcall fn_00682b40(void* self);
extern "C" void __cdecl fn_006a067a(void* p);
extern "C" void __fastcall fn_005d1cb0(void* self);

extern "C" void __fastcall fn_005d2410(char* self, int unusedEdx)
{
    void* list = self + 0x130;

    *(unsigned int*)(self + 0x000) = (unsigned int)g_0083bd2c;
    *(unsigned int*)(self + 0x010) = (unsigned int)g_0083bd1c;
    *(unsigned int*)(self + 0x014) = (unsigned int)g_0083bd14;
    *(unsigned int*)(self + 0x020) = (unsigned int)g_0083bd0c;
    *(unsigned int*)(self + 0x024) = (unsigned int)g_0083bcfc;
    *(unsigned int*)(self + 0x044) = (unsigned int)g_0083bcec;
    *(unsigned int*)(self + 0x064) = (unsigned int)g_0083bcdc;
    *(unsigned int*)(self + 0x084) = (unsigned int)g_0083bccc;
    *(unsigned int*)(self + 0x0a4) = (unsigned int)g_0083bcbc;
    *(unsigned int*)(self + 0x0c4) = (unsigned int)g_0083bcac;

    fn_00682b40(list);
    fn_006a067a(*(void**)list);
    fn_005d1cb0(self);
}
