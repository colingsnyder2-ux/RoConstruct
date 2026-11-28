// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
extern "C" char g_0084616c[];
extern "C" char g_0084617c[];
extern "C" char g_0084618c[];
extern "C" char g_0084619c[];
extern "C" char g_008461ac[];
extern "C" char g_008461bc[];
extern "C" char g_008461cc[];
extern "C" char g_008461d4[];
extern "C" char g_008461dc[];
extern "C" char g_008461ec[];

// INFERRED: unknown class layout; offsets taken from the disassembly.
struct Local_0062c1c0 {
    unsigned long words[76];
};

extern "C" void __fastcall fn_00682b40(void* list, int unusedEdx);
extern "C" void __cdecl fn_006a067a(void* p);
extern "C" void __fastcall fn_0062ba70(Local_0062c1c0* self, int unusedEdx);

extern "C" void __fastcall fn_0062c1c0(Local_0062c1c0* self, int unusedEdx)
{
    self->words[0]  = (unsigned)g_008461ec;
    self->words[4]  = (unsigned)g_008461dc;
    self->words[5]  = (unsigned)g_008461d4;
    self->words[8]  = (unsigned)g_008461cc;
    self->words[9]  = (unsigned)g_008461bc;
    self->words[17] = (unsigned)g_008461ac;
    self->words[25] = (unsigned)g_0084619c;
    self->words[33] = (unsigned)g_0084618c;
    self->words[41] = (unsigned)g_0084617c;
    self->words[49] = (unsigned)g_0084616c;

    void* list = &self->words[0x130 / 4];
    fn_00682b40(list, 0);
    fn_006a067a(*(void**)list);
    fn_0062ba70(self, 0);
}
