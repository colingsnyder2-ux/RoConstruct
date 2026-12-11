// EXACT 006a2001 nc_build 100.00 (was STOPGAP label)
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// 006a2001: CRT _EH_epilog3 (hand-written asm in the CRT, so inline asm is authentic here).
extern "C" __declspec(naked) void func_006a2001()
{
    __asm {
        mov ecx, [ebp-0x10]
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
