// =============================================================================
// AutoRecover_0048dc30.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0048dc30.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: no headers were supplied, so the boost::function / boost::any layouts below are
// INFERRED: the target is reached through an extern "C" fn_ wrapper that placement-news the

namespace RBX { class Instance; }

namespace boost
{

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

namespace boost
{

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
