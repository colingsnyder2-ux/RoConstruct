extern "C" char g_00810618[];

// INFERRED: the mangled target name (?attach@EventHandler@@QAEPAU1@UTriple@@I@Z) names a struct EventHandler
// and a struct Triple, and the real EventHandler header has no attach() member. So both types are declared
// locally, mirroring the verified analog, to produce the exact __thiscall member symbol.
struct Triple {
    unsigned int a, b, c;
};

// 0060a2f0: RBX::StringConverter<G3D::CoordinateFrame>::convertToValue
// INFERRED: takes one stack pointer argument and returns bool.
extern "C" bool __cdecl fn_0060a2f0(Triple* value);

struct EventHandler {
    void* state;
    unsigned int reserved;
    Triple payload;

    EventHandler* attach(Triple value, unsigned int unused);
};

EventHandler* EventHandler::attach(Triple value, unsigned int unused)
{
    Triple local = value;
    state = 0;

    if (!fn_0060a2f0(&local)) {
        Triple* destination = &payload;
        if (destination)
            *destination = local;
        state = reinterpret_cast<void*>(g_00810618);
        return this;
    }

    state = 0;
    return this;
}

struct Flag
{
    bool value;
};

// INFERRED: unknown global whose address is stored into *destination (vtable/type-info like object).
extern "C" char g_0092e9b8[];

// INFERRED: the call site pushes four stack args and the caller cleans up
// (add esp, 0x10 with no ecx setup), so this is declared __cdecl even though
// the suggested declaration says __thiscall/__fastcall.
extern "C" int __cdecl fn_0042b550(const void* source, void* destination, int operation, Flag flag);

// INFERRED: the target is a functor-manager style routine (source, destination, operation).
extern "C" void __cdecl fn_0042b870(const void* source, void* destination, int operation)
{
    if (operation != 3)
    {
        Flag flag = { false };
        fn_0042b550(source, destination, operation, flag);
    }
    else
    {
        *static_cast<const void**>(destination) = g_0092e9b8;
    }
}

// INFERRED: no headers were supplied, so the boost::function / boost::any layouts below are
// reconstructed from the disassembly. The holder vptr is at +0, the function object at +8
// (8-byte aligned), its vtable pointer at held+0 and its functor buffer at held+8.
// INFERRED: the target is reached through an extern "C" fn_ wrapper that placement-news the
// holder into 'self'. The holder constructor is expected to be inlined into it.

namespace RBX { class Instance; }

namespace boost {

template <class T> class shared_ptr { T* px; void* pn; };

namespace detail { namespace function {

enum functor_manager_operation_type { clone_functor_tag };

union __declspec(align(8)) function_buffer {
    void* obj_ptr;
    char data[16];
};

struct vtable_base {
    void (*manager)(const function_buffer& in, function_buffer& out,
                    functor_manager_operation_type op);
    // INFERRED: invoker lives in the vtable (not touched by the copy)
    void* invoker;
};

}}

template <class Sig, class Alloc> class function;

template <class Alloc>
class function<void(shared_ptr<RBX::Instance>), Alloc> {
public:
    __forceinline function(const function& f) : vtable(0)
    {
        if (f.vtable) {
            vtable = f.vtable;
            f.vtable->manager(f.functor, functor, detail::function::clone_functor_tag);
        }
    }
    ~function()
    {
        if (vtable) {
            vtable->manager(functor, functor, (detail::function::functor_manager_operation_type)0);
            vtable = 0;
        }
    }
    detail::function::vtable_base* vtable;
    detail::function::function_buffer functor;
};

}

namespace std { template <class T> class allocator; template <> class allocator<void> {}; }

void* operator new(unsigned int);

// local placement form without a null check (no throw() spec)
inline void* operator new(unsigned int, void* p, int) { return p; }

namespace boost {

class any {
public:
    class placeholder {
    public:
        virtual ~placeholder() {}
        virtual placeholder* clone() const = 0;
    };

    template <class ValueType>
    class holder : public placeholder {
    public:
        __forceinline holder(const ValueType& value) : held(value) {}
        virtual placeholder* clone() const { return new holder(held); }
        ValueType held;
    };
};

}

typedef boost::function<void(boost::shared_ptr<RBX::Instance>), std::allocator<void> > FlagStandFunction;
typedef boost::any::holder<FlagStandFunction> FlagStandHolder;

extern "C" FlagStandHolder* __fastcall fn_0048dc30(FlagStandHolder* self, int unusedEdx, const FlagStandFunction* f)
{
    return new (self, 0) FlagStandHolder(*f);
}

#include <new>
#include <cstddef>

// INFERRED: the callee at 0x6a0920 is the CRT operator new, called with a single size argument.
extern "C" void* fn_006a0920(unsigned size);

// INFERRED: holder<boost::function<...>> is a 0x28-byte object. Its out-of-line copy
// constructor lives at 0x49f5b0 and is called thiscall (ecx only, no edx) and returns this.
// It is declared as a real constructor and left undefined here, so the call site compiles to
// a plain thiscall that returns this. The linker alias below binds it to fn_0049f5b0.
struct FuncHolder
{
    char data[0x28];

    FuncHolder(const void* srcHeld);

    static void* operator new(size_t n)
    {
        return fn_006a0920((unsigned)n);
    }
    static void operator delete(void* p)
    {
        ::operator delete(p);
    }
};

// INFERRED: alias the undefined constructor symbol to the shared fn_0049f5b0 symbol (fastcall decoration).
#pragma comment(linker, "/alternatename:??0FuncHolder@@QAE@PBX@Z=@fn_0049f5b0@12")

extern "C" FuncHolder* __fastcall fn_0049f620(FuncHolder* self, int unusedEdx)
{
    // clone(): return new holder(held);  held lives at this+8
    return new FuncHolder((const char*)self + 8);
}

// INFERRED: file-local mimic of boost::function<void(shared_ptr<Instance>)>
// (vtable pointer at +0, functor buffer at +8) and of boost::any::holder<>,
// because the vendor boost headers are not available here.
struct FnVTable {
    void (__cdecl *manager)(const void* in, void* out, int op);
};

union FnBuffer {
    double align;
    char data[8];
};

struct FnBase {
    FnVTable* vtable;
    FnBuffer functor;

    __forceinline FnBase(const FnBase& f) : vtable(0)
    {
        if (f.vtable) {
            vtable = f.vtable;
            f.vtable->manager(&f.functor, &functor, 0);
        }
    }
    ~FnBase()
    {
        if (vtable)
            vtable->manager(&functor, &functor, 2);
    }
};

struct AnyPlaceholder {
    virtual ~AnyPlaceholder() {}
};

struct AnyHolder : AnyPlaceholder {
    FnBase held;
    __forceinline AnyHolder(const FnBase& value) : held(value) {}

    // INFERRED: placement new without throw() so no null test is emitted.
    static __forceinline void* operator new(size_t, void* p) { return p; }
    static __forceinline void operator delete(void*, void*) {}
};

extern "C" AnyHolder* __fastcall fn_004b1dc0(AnyHolder* self, int unusedEdx, const FnBase* value)
{
    return new (self) AnyHolder(*value);
}

#include <stddef.h>

// INFERRED: fn_006a0920 is the CRT allocator (operator new); the disassembly pushes one
// argument (0x28) and pops 4 bytes afterwards, so it is declared with a single parameter.
extern "C" void* fn_006a0920(size_t size);

// INFERRED: layout stand-in for any::holder<boost::function<void(shared_ptr<Instance>)>>,
// size 0x28. Its copy constructor is the real __thiscall helper at 0x004b1dc0
// (sets the vptr and copies the function). It is declared as a constructor so the
// compiler emits a true __thiscall call (no edx setup).
// NOTE: the constructor's symbol is not fn_004b1dc0; it is declared here only so the
// call is a real __thiscall.
struct HolderFn
{
    char data[0x28];
    static void* operator new(size_t) { return fn_006a0920(0x28); }
    // INFERRED: the unwind path of the new-expression frees through the normal operator delete.
    static void operator delete(void* p) { ::operator delete(p); }
    HolderFn(const void* value);
};

// any::holder<function<...>>::clone() const  { return new holder(held); }
extern "C" HolderFn* __fastcall fn_004b1e30(HolderFn* self, int unusedEdx)
{
    return new HolderFn((const char*)self + 8);
}
