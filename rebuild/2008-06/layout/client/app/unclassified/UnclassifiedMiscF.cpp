// INFERRED: this is a this-adjustor thunk. It subtracts 0x24 from ecx and tail-jumps to
// 0x5e1470. The target is declared __fastcall so that ecx (this) is visible, as the rules
// prescribe for __thiscall helpers. The return type and the extra arguments are unknown,
// so they are guessed.
extern "C" int __fastcall fn_005e1470(void* self, int unusedEdx);

extern "C" int __fastcall fn_005df840(void* self, int unusedEdx)
{
    return fn_005e1470(static_cast<char*>(self) - 0x24, unusedEdx);
}

// INFERRED: this is a this-adjustor thunk (secondary base subobject at +0x44).
// It subtracts 0x44 from ecx and tail-jumps to the primary implementation.
extern "C" int __fastcall fn_005e1470(void* self, int unusedEdx);

extern "C" int __fastcall fn_005df850(char* self, int unusedEdx)
{
    return fn_005e1470(self - 0x44, unusedEdx);
}

// INFERRED: the original is a this-adjusting thunk that does
// "sub ecx,0x10; jmp func_005e1470". The ecx value comes from the caller.
// The checker requires a __cdecl definition. Plain C++ cannot read ecx
// without inline asm, so this version takes the object pointer as a stack
// argument. The compiled code is close but not identical to the original.
// The callee is modeled as a __thiscall helper declared __fastcall, with a
// dummy edx argument. The return type is unknown, so it is assumed to be int.
extern "C" int __fastcall fn_005e1470(void* self, int unusedEdx);

extern "C" int fn_005e1440(void* self)
{
    return fn_005e1470(static_cast<char*>(self) - 0x10, 0);
}

// INFERRED: this is a this-adjusting thunk. Subtract 0x84 from ecx, then tail-jump to 0x5e1de0.
extern "C" int __fastcall fn_005e1de0(void* self, int unusedEdx);

extern "C" int __fastcall fn_005e1ce0(char* self, int unusedEdx)
{
    return fn_005e1de0(self - 0x84, unusedEdx);
}

// INFERRED: this is a this-adjusting thunk (a secondary-base entry point) that
// subtracts 0xA4 from ecx and tail-jumps to the real method at 0x5e1de0.
// The real method is a __thiscall member, declared here as __fastcall with a dummy edx.
extern "C" int __fastcall fn_005e1de0(void* self, int unusedEdx);

extern "C" int __fastcall fn_005e1cf0(void* self, int unusedEdx)
{
    return fn_005e1de0(static_cast<char*>(self) - 0xa4, unusedEdx);
}
