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

// INFERRED: this is a this-adjusting thunk (secondary base subobject at +0x10 -> primary object)
// that tail-jumps to the real implementation at 0x0057bbe0 (sub ecx,0x10 / jmp).
// The callee receives the adjusted object pointer in ecx (thiscall modelled as __fastcall).
extern "C" int __fastcall fn_0057bbe0(void* self, int unusedEdx);

// INFERRED: declared __cdecl per the ABI requirement (plain ret, caller pops); the object
// pointer is modelled as the single argument.
extern "C" int __cdecl fn_0057b140(char* self)
{
    return fn_0057bbe0(self - 0x10, 0);
}

// INFERRED: the target is a compiler-generated adjustor thunk: it subtracts 16 from `this`
// and jumps to the primary vector deleting destructor at 0x005837e0. It cannot be written
// directly, so this file arranges for the compiler to emit it.
// INFERRED: no native headers were found, so minimal local stand-in declarations are used.
// INFERRED: layout is a 16-byte polymorphic primary base (vptr + 12 bytes), followed by a
// second polymorphic base at offset 16 that has a virtual destructor.
// INFERRED: MSVC only puts the vector deleting destructor (??_E) in the vftable, instead of
// the scalar one (??_G), when delete[] is applied to the class type. A helper that does
// delete[] forces this, so the ??_E adjustor{16} thunk gets emitted.

namespace RBX {

    // Declaration only: the definition is char sModel[] = "Model" (NativeWorkspaceClassNames.cpp); a second
    // null char* definition here broke ODR (auto/odrdiff.json: sizes 4 vs 10/47) and could win at link time.
    extern char* sModel; // INFERRED: non-const char* variable used as the template argument

    class Instance {
    public:
        Instance() {}
        virtual ~Instance() {}
        int instancePad[3];
    };

    class PVInstance : public Instance {
    public:
        PVInstance() {}
    };

    class ModelInstance : public PVInstance {
    public:
        ModelInstance() {}
    };

    class DtorBase {
    public:
        DtorBase() {}
        virtual ~DtorBase() {}
    };

    template<class T, class Base, char*& name>
    class FactoryProduct : public T, public DtorBase {
    public:
        FactoryProduct() {}
        // INFERRED: helper that forces vector deleting destructor generation
        static void destroyArray(FactoryProduct* p) { delete[] p; }
    protected:
        virtual ~FactoryProduct() {}
    };

    template class FactoryProduct<ModelInstance, PVInstance, sModel>;
}
