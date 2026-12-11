// =============================================================================
// StopgapCrtSeh.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/StopgapCrtSeh.cpp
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

extern "C" {
extern unsigned int __security_cookie;
int __cdecl _except_handler4(...);
__declspec(naked) void __cdecl _SEH_prolog4(void)
{
    __asm {
        push offset _except_handler4
        push dword ptr fs:[0]
        mov eax, dword ptr [esp + 0x10]
        mov dword ptr [esp + 0x10], ebp
        lea ebp, [esp + 0x10]
        sub esp, eax
        push ebx
        push esi
        push edi
        mov eax, dword ptr [__security_cookie]
        xor dword ptr [ebp - 4], eax
        xor eax, ebp
        push eax
        mov dword ptr [ebp - 0x18], esp
        push dword ptr [ebp - 8]
        mov eax, dword ptr [ebp - 4]
        mov dword ptr [ebp - 4], 0xfffffffe
        mov dword ptr [ebp - 8], eax
        lea eax, [ebp - 0x10]
        mov dword ptr fs:[0], eax
        ret
    }
}
__declspec(naked) void __cdecl _SEH_epilog4(void)
{
    __asm {
        mov ecx, dword ptr [ebp - 0x10]
        mov dword ptr fs:[0], ecx
        pop ecx
        pop edi
        pop edi
        pop esi
        pop ebx
        mov esp, ebp
        pop ebp
        push ecx
        ret
    }
}
}
