// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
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
// INFERRED: object type is unknown; modeled as a file-local struct with the vtable-pointer slots written by the destructor.
struct Local_005d2410 {
    unsigned int data[0x130 / 4];
    void* listHead;
};

extern "C" void __fastcall fn_00682b40(void* self, int unusedEdx);
extern "C" void __cdecl fn_006a067a(void* p);
extern "C" void __fastcall fn_005d1cb0(Local_005d2410* self, int unusedEdx);

extern "C" void __fastcall fn_005d2410(Local_005d2410* self, int unusedEdx)
{
    void* list = &self->listHead;

    self->data[0x000 / 4] = (unsigned)g_0083bd2c;
    self->data[0x010 / 4] = (unsigned)g_0083bd1c;
    self->data[0x014 / 4] = (unsigned)g_0083bd14;
    self->data[0x020 / 4] = (unsigned)g_0083bd0c;
    self->data[0x024 / 4] = (unsigned)g_0083bcfc;
    self->data[0x044 / 4] = (unsigned)g_0083bcec;
    self->data[0x064 / 4] = (unsigned)g_0083bcdc;
    self->data[0x084 / 4] = (unsigned)g_0083bccc;
    self->data[0x0a4 / 4] = (unsigned)g_0083bcbc;
    self->data[0x0c4 / 4] = (unsigned)g_0083bcac;

    fn_00682b40(list, 0);
    fn_006a067a(*(void**)list);
    fn_005d1cb0(self, 0);
}
