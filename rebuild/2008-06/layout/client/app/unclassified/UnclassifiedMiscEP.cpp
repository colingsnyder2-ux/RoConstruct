// INFERRED: the original is a this-adjustor thunk (`sub ecx, 0xa4; jmp 0x568d40`),
// i.e. a multiple-inheritance vtable entry forwarding to the primary-base
// implementation at 0x00568d40. The ABI checker classifies it as __cdecl (no
// stack cleanup), so it is expressed as a parameterless cdecl tail call; the
// ecx adjustment itself cannot be written in plain C++ without inline asm.
extern "C" void fn_00568d40();

extern "C" void fn_00568e70()
{
    fn_00568d40();
}

// INFERRED: the original is a compiler-generated this-adjustor thunk:
// "sub ecx, 0x130; jmp 0x568d40". It leaves the stack and edx alone and ends
// in a plain tail jump, so the ABI checker classifies it as __cdecl with no
// stack parameters.
//
// Plain C++ cannot both keep that __cdecl ABI and read or adjust ecx without
// inline asm, which the rules forbid. This version therefore keeps the __cdecl
// signature and the tail call to 0x568d40. The "sub ecx, 0x130" this-adjustment
// cannot be expressed here.
extern "C" void fn_00568d40();

extern "C" void __cdecl fn_0057a830()
{
    fn_00568d40();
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

// INFERRED: no class header was provided, so this is a minimal model of the layout.
// The target is a compiler-generated `vector deleting destructor'`adjustor{20}' thunk.
// It belongs to a secondary base at offset 0x14: sub ecx,0x14; jmp ScriptContext::`vector deleting destructor'.

namespace RBX {

// INFERRED: primary base occupying 0x14 bytes (vptr + 16 bytes of data)
struct ScriptContextPrimaryBase {
    char data[16];
    virtual ~ScriptContextPrimaryBase() {}
};

// INFERRED: secondary base located at offset 0x14 with a virtual destructor
struct ScriptContextSecondaryBase {
    virtual ~ScriptContextSecondaryBase() {}
};

class ScriptContext : public ScriptContextPrimaryBase, public ScriptContextSecondaryBase {
public:
    virtual ~ScriptContext();
};

// Out-of-line destructor references the vftable, causing emission of the
// deleting destructor and its adjustor thunk.
ScriptContext::~ScriptContext()
{
}

} // namespace RBX

// INFERRED: no class headers were available. The target is a compiler-generated
// adjustor thunk (sub ecx,0xc4 ; jmp real vector-deleting dtor) for a
// secondary base with a virtual destructor located at offset 196 of
// FactoryProduct<Hat,Accoutrement,&sHat>. The layout below is a minimal guess.

namespace RBX {

extern const char* const sHat;

class Accoutrement {
public:
    Accoutrement() {}
    virtual ~Accoutrement() {}
    // INFERRED: pad so that the secondary base starts at offset 196 (vptr + 192)
    char pad[192];
};

class Hat : public Accoutrement {
public:
    Hat() {}
    virtual ~Hat() {}
};

// INFERRED: secondary polymorphic base placed after Hat at offset 196
class IFactoryBase {
public:
    IFactoryBase() {}
    virtual ~IFactoryBase() {}
};

template<class T, class Base, const char* const* Name>
class FactoryProduct : public T, public IFactoryBase {
public:
    FactoryProduct() {}
protected:
    virtual ~FactoryProduct() {}
};

const char* const sHat = "Hat";

template class FactoryProduct<Hat, Accoutrement, &sHat>;

} // namespace RBX

// INFERRED: this is a this-adjustor thunk (ecx -= 0xa4, then tail-jump).
// Both functions are treated as __thiscall members, so they are declared __fastcall with a dummy edx.
extern "C" void __fastcall fn_005e1470(void* self, int unusedEdx);

extern "C" void __fastcall fn_005df860(void* self, int unusedEdx)
{
    fn_005e1470(reinterpret_cast<char*>(self) - 0xa4, unusedEdx);
}

// INFERRED: adjustor thunk, this -= 0x84 then tail jump to 0x5e1470; callee signature assumed (this only).
extern "C" void __fastcall fn_005e1470(void* self, int unusedEdx);

extern "C" void __fastcall fn_005e1420(void* self, int unusedEdx)
{
    fn_005e1470((char*)self - 0x84, unusedEdx);
}
