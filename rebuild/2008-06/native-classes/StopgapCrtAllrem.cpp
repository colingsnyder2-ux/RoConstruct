// native-flags: /O2 /GS- /EHsc /MD /D_MBCS
// STOPGAP CRT _allrem (006a1e90, signed 64-bit remainder): the CRT routine is hand-written assembly, so inline asm is authentic. STOPGAP marker: only fills undefined names.
extern "C" __declspec(naked) __int64 __stdcall _allrem(__int64 dividend, __int64 divisor)
{
    __asm {
        push ebx
        push edi
        xor edi, edi
        mov eax, dword ptr [esp + 0x10]
        or eax, eax
        jge L1
        inc edi
        mov edx, dword ptr [esp + 0xc]
        neg eax
        neg edx
        sbb eax, 0
        mov dword ptr [esp + 0x10], eax
        mov dword ptr [esp + 0xc], edx
L1:     mov eax, dword ptr [esp + 0x18]
        or eax, eax
        jge L2
        mov edx, dword ptr [esp + 0x14]
        neg eax
        neg edx
        sbb eax, 0
        mov dword ptr [esp + 0x18], eax
        mov dword ptr [esp + 0x14], edx
L2:     or eax, eax
        jne L3
        mov ecx, dword ptr [esp + 0x14]
        mov eax, dword ptr [esp + 0x10]
        xor edx, edx
        div ecx
        mov eax, dword ptr [esp + 0xc]
        div ecx
        mov eax, edx
        xor edx, edx
        dec edi
        jns Lneg
        jmp Lpop
L3:     mov ebx, eax
        mov ecx, dword ptr [esp + 0x14]
        mov edx, dword ptr [esp + 0x10]
        mov eax, dword ptr [esp + 0xc]
L6:     shr ebx, 1
        rcr ecx, 1
        shr edx, 1
        rcr eax, 1
        or ebx, ebx
        jne L6
        div ecx
        mov ecx, eax
        mul dword ptr [esp + 0x18]
        xchg ecx, eax
        mul dword ptr [esp + 0x14]
        add edx, ecx
        jb L7
        cmp edx, dword ptr [esp + 0x10]
        ja L7
        jb L8
        cmp eax, dword ptr [esp + 0xc]
        jbe L8
L7:     sub eax, dword ptr [esp + 0x14]
        sbb edx, dword ptr [esp + 0x18]
L8:     sub eax, dword ptr [esp + 0xc]
        sbb edx, dword ptr [esp + 0x10]
        dec edi
        jns Lpop
Lneg:   neg edx
        neg eax
        sbb edx, 0
Lpop:   pop edi
        pop ebx
        ret 0x10
    }
}
