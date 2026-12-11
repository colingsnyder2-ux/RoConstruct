// INFERRED: the original is a this-adjustor thunk: "sub ecx,0x150; jmp 0x568d40".
// The receiver is a secondary-base subobject, so the real object pointer is
// this - 0x150. The callee is unnamed, so it is declared __fastcall
// (ecx = this, edx dummy).
// INFERRED: the target must be defined __cdecl to match the required ABI, so
// the receiver is taken as a plain parameter. This cannot reproduce the
// register-only thunk exactly, because plain C++ cannot read ecx.
extern "C" void __fastcall fn_00568d40(void* self, int unusedEdx);

extern "C" void fn_0057a840(void* self)
{
    fn_00568d40(reinterpret_cast<char*>(self) - 0x150, 0);
}

// INFERRED: this-adjusting thunk. It subtracts 0x14 from the secondary-base
// subobject pointer and tail-jumps to func_0057bbe0, a member that takes only
// the object pointer in ecx. A single-parameter __fastcall passes that pointer
// in ecx. The return type is a guess.
extern "C" int __fastcall fn_0057bbe0(char* self);

// INFERRED: the target is declared __cdecl as the ABI check requires. The
// object pointer is taken as a plain argument.
extern "C" int __cdecl fn_0057b150(char* self)
{
    return fn_0057bbe0(self - 0x14);
}
