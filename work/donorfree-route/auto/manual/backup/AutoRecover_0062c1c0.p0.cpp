// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS

// INFERRED: unknown class layout; offsets taken from the disassembly.
struct Local_0062c1c0 {
    unsigned long words[76];
};

extern "C" void __fastcall fn_00682b40(void* list, int unusedEdx);
extern "C" void __cdecl fn_006a067a(void* p);
extern "C" void __fastcall fn_0062ba70(Local_0062c1c0* self, int unusedEdx);

extern "C" void __fastcall fn_0062c1c0(Local_0062c1c0* self, int unusedEdx)
{
    self->words[0]  = 0x008461ec;
    self->words[4]  = 0x008461dc;
    self->words[5]  = 0x008461d4;
    self->words[8]  = 0x008461cc;
    self->words[9]  = 0x008461bc;
    self->words[17] = 0x008461ac;
    self->words[25] = 0x0084619c;
    self->words[33] = 0x0084618c;
    self->words[41] = 0x0084617c;
    self->words[49] = 0x0084616c;

    void* list = &self->words[0x130 / 4];
    fn_00682b40(list, 0);
    fn_006a067a(*(void**)list);
    fn_0062ba70(self, 0);
}
