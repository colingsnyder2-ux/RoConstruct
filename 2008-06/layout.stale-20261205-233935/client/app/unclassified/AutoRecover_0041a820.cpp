// =============================================================================
// AutoRecover_0041a820.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0041a820.cpp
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

// INFERRED: the boost headers are not available here, so a minimal boost::function layout is reproduced locally.
// INFERRED: the vendor namespace nesting, template arguments and boost::function layout are guessed from the disassembly.
#include <new>

namespace RBX { class Instance; }

namespace boost
{

template<class T> class shared_ptr;

namespace detail { namespace function {

union __declspec(align(8)) function_buffer {
    void* obj_ptr;
    char data[8];
};

enum functor_manager_operation_type { clone_functor_tag = 0, destroy_functor_tag = 2 };

struct vtable_base {
    void (*manager)(const function_buffer& in, function_buffer& out, functor_manager_operation_type op);
};

}}

struct function_base_impl {
    detail::function::vtable_base* vtable;
    mutable detail::function::function_buffer functor;

    function_base_impl() : vtable(0) {}
    ~function_base_impl() {
        if (vtable) {
            vtable->manager(functor, functor, detail::function::destroy_functor_tag);
            vtable = 0;
        }
    }
};

template<class Sig, class Alloc>
struct function : function_base_impl {
    function() {}
    function(const function& f) : function_base_impl() {
        this->assign_to_own(f);
    }
    void assign_to_own(const function& f) {
        if (f.vtable) {
            this->vtable = f.vtable;
            f.vtable->manager(f.functor, this->functor, detail::function::clone_functor_tag);
        }
    }
};

class any {
public:
    struct placeholder {
        virtual ~placeholder() {}
    };

    template<class ValueType>
    struct holder : placeholder {
        holder(const ValueType& value) : held(value) {}
        virtual ~holder() {}
        ValueType held;
    };
};

}

typedef boost::function<void(boost::shared_ptr<RBX::Instance>), void> FlagStandFn;
typedef boost::any::holder<FlagStandFn> FlagStandHolder;

extern "C" FlagStandHolder* __fastcall fn_0041a820(FlagStandHolder* self, int unusedEdx, const FlagStandFn* f)
{
    return new (self) FlagStandHolder(*f);
}
