// INFERRED: the original is a this-adjustor thunk: it subtracts 0x44 from the
// secondary-base subobject pointer and tail-jumps to the real method at 0x568d40.
// INFERRED: the target must be __cdecl per the ABI checker, so the object pointer is
// taken as a stack argument and forwarded in ecx to the __thiscall method (declared
// __fastcall with a dummy edx). Expected codegen: mov ecx,[esp+4]; sub ecx,0x44; jmp.
extern "C" void __fastcall fn_00568d40(void* self, int unusedEdx);

extern "C" void __cdecl fn_00568e90(void* self)
{
    fn_00568d40(reinterpret_cast<void*>(reinterpret_cast<unsigned int>(self) - 0x44u), 0);
}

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

// INFERRED: This is the compiler-generated `adjustor{20}` thunk for the vector
// deleting destructor of
//   RBX::FactoryProduct<RBX::ModelInstance, RBX::PVInstance, &RBX::sModel>.
// It moves `this` back by 0x14 to the primary subobject and then tail-jumps to
// the primary `vector deleting destructor` at 0x005837e0.
//
// C++ source cannot define an adjustor thunk directly, and no class headers
// were provided. Per the ABI check (plain ret, caller pops), it is modelled
// here as a __cdecl function with `this` passed explicitly. The callee uses
// the same convention, so /O2 can still emit a tail jump.

// INFERRED: primary vector deleting destructor, modelled with the same
// convention so the call can become a tail call.
extern "C" void* __cdecl fn_005837e0(void* self, unsigned int flags);

// INFERRED: named target expressed with the fixed fn_<address> convention,
// because an `adjustor{20}` thunk has no definable C++ member name.
extern "C" void* __cdecl fn_00583850(void* self, unsigned int flags)
{
    // sub ecx, 0x14 ; jmp 0x5837e0
    return fn_005837e0((void*)((char*)self - 0x14), flags);
}

// INFERRED: no headers were provided, so the class layout below is a minimal stand-in.
// The thunk "sub ecx,0x14; jmp <vector deleting dtor>" is compiler-generated: it is the
// vtable entry for a secondary base subobject at offset 20 that has a virtual destructor.
// The class layout is reconstructed so that the compiler emits exactly that adjustor thunk.
// The mangled name requires RootInstance and NonFactoryProduct to be declared as 'class' (V prefix).

namespace RBX {

// Declaration only: defined as char sWorkspace[] = "Workspace" in NativeWorkspaceClassNames.cpp (odrdiff: 4 vs 47 B).
extern char* sWorkspace;

// INFERRED: primary base of 20 bytes (vptr + 16 bytes of data) placing the second base at +20
class InstanceBase {
public:
    int data[4];
    InstanceBase() {}
    virtual ~InstanceBase() {}
    virtual void primaryVirtual() {}
};

// INFERRED: secondary polymorphic base with a virtual destructor
class RootInstance {
public:
    int rootData;
    RootInstance() : rootData(0) {}
    virtual ~RootInstance() {}
};

template<class Product, char** Name>
class NonFactoryProduct : public InstanceBase, public Product {
public:
    NonFactoryProduct() {}
    virtual ~NonFactoryProduct() {}
};

// Explicit instantiation emits the vtables, the vector deleting destructor, and the
// `adjustor{20}' thunk for the RootInstance subobject.
template class NonFactoryProduct<RootInstance, &sWorkspace>;

}
