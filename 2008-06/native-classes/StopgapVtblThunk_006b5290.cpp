// native-flags: /O2 /GS- /EHsc /MD /D_MBCS
// STOPGAP 006b5290: 8-byte virtual-call thunk of an XTP command-bar class (`mov eax,[ecx]; jmp [eax+0x1f4]`, vtable slot 125). INFERRED: the real method name is unknown (registry has none);
// a compiler-generated thunk, reproduced with a naked tail jump because the check compiler emits `mov edx,[eax+1f4]; jmp edx` (10 B). Only fills the undefined name.
extern "C" __declspec(naked) void __fastcall XtpCmdBarThunk006b5290(void* self)
{
    __asm {
        mov eax, dword ptr [ecx]
        jmp dword ptr [eax + 0x1f4]
    }
}
