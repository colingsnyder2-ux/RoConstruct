// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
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

    self->data[0x000 / 4] = 0x83bd2c;
    self->data[0x010 / 4] = 0x83bd1c;
    self->data[0x014 / 4] = 0x83bd14;
    self->data[0x020 / 4] = 0x83bd0c;
    self->data[0x024 / 4] = 0x83bcfc;
    self->data[0x044 / 4] = 0x83bcec;
    self->data[0x064 / 4] = 0x83bcdc;
    self->data[0x084 / 4] = 0x83bccc;
    self->data[0x0a4 / 4] = 0x83bcbc;
    self->data[0x0c4 / 4] = 0x83bcac;

    fn_00682b40(list, 0);
    fn_006a067a(*(void**)list);
    fn_005d1cb0(self, 0);
}
