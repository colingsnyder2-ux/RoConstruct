// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS

// INFERRED: the real class is a BodyMover subclass that isn't in the headers, so a unique file-local type with the same vtable-slot offsets stands in for it.
struct Local_0062f780 {
    unsigned int words[79];
};

// BodyMover::BodyMover(const char*), the protected base constructor (thiscall).
extern "C" void __fastcall fn_0062e320(Local_0062f780* self, int unusedEdx, const char* name);

extern "C" Local_0062f780* __fastcall fn_0062f780(Local_0062f780* self, int unusedEdx, const char* name)
{
    // Pass edx through unchanged so the compiler doesn't emit an extra xor edx,edx.
    fn_0062e320(self, unusedEdx, name);
    self->words[0] = 0x0084709c;
    self->words[4] = 0x0084708c;
    self->words[5] = 0x00847084;
    self->words[8] = 0x0084707c;
    self->words[9] = 0x0084706c;
    self->words[17] = 0x0084705c;
    self->words[25] = 0x0084704c;
    self->words[33] = 0x0084703c;
    self->words[41] = 0x0084702c;
    self->words[49] = 0x0084701c;
    self->words[76] = 0x00847000;
    self->words[78] = 0x00846ff4;
    return self;
}
