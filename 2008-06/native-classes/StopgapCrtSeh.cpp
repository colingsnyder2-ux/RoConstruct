// native-flags: /O2 /GS- /EHsc /MD /D_MBCS
// STOPGAP CRT helpers of the exe's static CRT (VC8 _SEH_prolog4 / _SEH_epilog4: originally hand-written assembly, so inline asm is authentic here).
// 006a1fbc _SEH_prolog4, 006a2001 _SEH_epilog4. STOPGAP marker: natives marked STOPGAP only fill undefined names, so the real CRT lib wins if the link supplies it.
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
