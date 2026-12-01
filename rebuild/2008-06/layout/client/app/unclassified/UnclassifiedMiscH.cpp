// INFERRED: no class header was available, so the compiler-generated adjustor
// thunk cannot be produced from the real class. It is emulated by a __fastcall
// forwarder that adjusts ecx by -0xC4 and tail-jumps (same stack args, edx
// passed through untouched) to the real vector deleting destructor at 0x005b6e20.
extern "C" void* __fastcall fn_005b6e20(void* self, int unusedEdx, unsigned int flags);

extern "C" void* __fastcall FactoryProduct_SoundChannel_vdtor_adjustor196(char* self, int edx, unsigned int flags)
{
    return fn_005b6e20(self - 0xC4, edx, flags);
}

// Compiler-generated adjustor thunk:
//   sub ecx,0x10 ; jmp <BackpackItem vector deleting destructor>
// INFERRED: primary base is 16 bytes; secondary base with virtual dtor at +16.

namespace RBX {

struct BackpackItemPrimaryBase {
    virtual ~BackpackItemPrimaryBase() {}
    int pad[3];
};

struct BackpackItemSecondaryBase {
    virtual ~BackpackItemSecondaryBase() {}
    int pad2;
};

class BackpackItem : public BackpackItemPrimaryBase, public BackpackItemSecondaryBase {
public:
    virtual ~BackpackItem();
    int data;
};

BackpackItem::~BackpackItem()
{
}

} // namespace RBX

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
