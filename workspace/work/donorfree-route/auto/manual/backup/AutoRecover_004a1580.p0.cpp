// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// INFERRED: the object is a multiple-inheritance class whose vtable pointers are reset
// before tail-jumping into the shared base cleanup (fn_004ac830).
// INFERRED: the original takes the object in ecx (thiscall-like), but the ABI check
// classifies it as __cdecl because it has no ret, so it is declared plain cdecl here.
struct Local_004a1580 {
    unsigned int data[78];
};

extern "C" void fn_004ac830(Local_004a1580* self);

extern "C" void fn_004a1580(Local_004a1580* self)
{
    self->data[0]  = 0x0082336C;
    self->data[4]  = 0x00823360;
    self->data[5]  = 0x00823358;
    self->data[8]  = 0x00823350;
    self->data[9]  = 0x00823340;
    self->data[17] = 0x00823330;
    self->data[25] = 0x00823320;
    self->data[33] = 0x00823310;
    self->data[41] = 0x00823300;
    self->data[49] = 0x008232F0;
    self->data[76] = 0x008232C0;
    self->data[77] = 0x008232B4;
    fn_004ac830(self);
}
