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

// 00595780: this-adjustor thunk (add ecx, 4; jmp 00595700). 00595700 is
// shared_ptr<slot_base::data_t>::reset<data_t>(data_t*) (thiscall, ret 4), so the thunk forwards its one stack argument.
// INFERRED: the earlier draft dropped that argument, which left the stack 4 bytes off after every call.
extern "C" void __fastcall fn_00595700(void* self, int unusedEdx, void* p);

extern "C" void __fastcall fn_00595780(void* self, int unusedEdx, void* p)
{
    fn_00595700((char*)self + 4, unusedEdx, p);
}

// INFERRED: no Workspace header was available, so the real class-member name
// of this compiler-generated adjustor thunk cannot be written directly. The
// fn_<addr> convention is used instead. The thunk adjusts `this` by -16 and
// tail-jumps to the primary vector deleting destructor at 0x005a3050.
// INFERRED: because the thunk's own code is a bare `jmp` with no `ret`, its ABI
// is modelled as __cdecl (caller pops), with `this` and the flags passed as
// plain arguments.

extern "C" void* fn_005a3050(void* self, unsigned int flags);

extern "C" void* fn_005a2c80(void* self, unsigned int flags)
{
    return fn_005a3050((char*)self - 16, flags);
}

// INFERRED: no class headers were available. This is a minimal stand-in layout in which
// FactoryProduct<ScriptContext, Instance, sScriptContext> has a secondary polymorphic base
// at offset 16. The compiler then emits the `vector deleting destructor'`adjustor{16}'
// thunk (sub ecx,0x10; jmp real vector deleting dtor) when the vtable is emitted.
// The thunk cannot be written directly in C++.
// INFERRED: an explicit constructor is provided so the explicit instantiation emits the
// vtable and with it the deleting-destructor thunks.

namespace RBX {

extern char* sScriptContext;

class Instance {
public:
    Instance() {}
    virtual ~Instance() {}
protected:
    int pad[3]; // INFERRED: Instance + ScriptContext occupy 16 bytes up to the second base
};

class ScriptContext : public Instance {
public:
    ScriptContext() {}
    virtual ~ScriptContext() {}
};

// INFERRED: secondary base with a virtual destructor (the factory/creatable interface)
class FactoryBase {
public:
    FactoryBase() {}
    virtual ~FactoryBase() {}
};

template<class T, class B, char*& name>
class FactoryProduct : public T, public FactoryBase {
public:
    FactoryProduct() {}
protected:
    virtual ~FactoryProduct() {}
};

template class FactoryProduct<ScriptContext, Instance, sScriptContext>;

} // namespace RBX

// INFERRED: no class header was available, and a compiler-generated adjustor thunk
// cannot be written as ordinary C++. The original is "sub ecx,0x10 ; jmp 0x5aed20",
// which has no ret of its own, so the checker classes it as __cdecl.
// I model it as a free __cdecl function that subtracts 16 from `this` and forwards to
// the real vector deleting destructor at 0x005aed20 (thiscall, modelled as __fastcall).
// The extern "C" name fn_005ae6d0 stands in for ??_EScriptContext@RBX@@WBA@AEPAXI@Z.

extern "C" void* __fastcall fn_005aed20(void* self, int unusedEdx, unsigned int flags);

extern "C" void* fn_005ae6d0(void* self, unsigned int flags)
{
    return fn_005aed20(static_cast<char*>(self) - 16, 0, flags);
}

// INFERRED: no Accoutrement class header was available, so the adjustor thunk is written
// as a plain C-linkage function instead of the real
// RBX::Accoutrement::`vector deleting destructor'`adjustor{164}' member.
// INFERRED: 0x5b15c0 is the primary vector deleting destructor of RBX::Accoutrement
// (__thiscall: this in ecx, flags on the stack, callee pops), declared here as __fastcall
// with a dummy edx argument.
extern "C" void* __fastcall fn_005b15c0(void* self, int unusedEdx, unsigned int flags);

// INFERRED: the target is reported as __cdecl, so the object pointer and flags are taken
// as ordinary stack parameters. The original code subtracts 0xa4 from this and tail-jumps
// to the primary deleting destructor.
extern "C" void* __cdecl fn_005b0f40(void* self, unsigned int flags)
{
    // this -= 164; forward to the real deleting destructor.
    return fn_005b15c0((void*)((unsigned int)self - 0xa4u), 0, flags);
}

// INFERRED: no class header was available. The real body at 0x005b2ea0 is the primary
// `vector deleting destructor' of RBX::FactoryProduct<RBX::Hat, RBX::Accoutrement, &RBX::sHat>,
// which is __thiscall (ecx = this, one stack arg = flags). Declared __fastcall with a dummy edx.
extern "C" void* __fastcall fn_005b2ea0(void* self, int unusedEdx, unsigned int flags);

// INFERRED: the compiler-generated adjustor{164} thunk (sub ecx,0xa4 ; jmp 0x5b2ea0) cannot be
// spelled in plain C++ with its mangled name. The ABI checker classifies the target as __cdecl
// (no ret N), so it is modelled as a cdecl forwarder that subtracts the 0xa4 (164) byte
// adjustor offset from the subobject pointer and forwards to the primary destructor.
// INFERRED: named fn_005b1300 after its address per the fixed naming convention.
extern "C" void* __cdecl fn_005b1300(char* self, unsigned int flags)
{
    return fn_005b2ea0(self - 0xa4, 0, flags);
}

// INFERRED: no class header is available for RBX::Hat / DescribedCreatable, so the
// vtordisp{-4,464} vector-deleting-destructor thunk is written as a plain function.
// It adjusts `this` by the vtordisp value stored at this-4 and then by 0x1d0,
// and forwards to the real vector deleting destructor at 0x005b2ea0.
// INFERRED: the checker reports the original as __cdecl, so the adjusted object
// pointer is passed explicitly as the first argument.

extern "C" void* __fastcall fn_005b2ea0(void* self, int unusedEdx, unsigned int flags);

extern "C" void* __cdecl fn_005b2ce0(char* self, unsigned int flags)
{
    int vtordisp = *reinterpret_cast<int*>(self - 4);
    return fn_005b2ea0(self - vtordisp - 0x1d0, 0, flags);
}
