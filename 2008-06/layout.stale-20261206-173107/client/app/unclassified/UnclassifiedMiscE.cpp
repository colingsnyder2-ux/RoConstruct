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
