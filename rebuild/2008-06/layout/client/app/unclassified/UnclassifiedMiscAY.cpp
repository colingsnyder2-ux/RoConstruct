// INFERRED: the real Name header path is unknown, so RBX::Name is declared minimally here to avoid guessing an include.
namespace RBX {
    class Name {
    public:
        static const Name& declare(const char* name, int index);
    };
}

// INFERRED: global is a reference to the interned Name (stores the returned pointer at 0x96ee44).
const RBX::Name& tag_mapping_fidelity = RBX::Name::declare("mapping_fidelity", -1);


// INFERRED: global at 0x96ee48 is a reference to the declared Name. extern keeps external linkage
// so the dynamic initializer is emitted as ??__Etag_roblox_part@@YAXXZ.
extern const RBX::Name& tag_roblox_part;
const RBX::Name& tag_roblox_part = RBX::Name::declare("roblox_part", -1);


// INFERRED: the global is a reference, so the compiler stores the pointer returned by declare.
const RBX::Name& tag_shape = RBX::Name::declare("shape", -1);

#include <new>
#include <boost/any.hpp>
#include <boost/shared_ptr.hpp>

// INFERRED: boost::any_cast<shared_ptr<T> >(any&) returning by value through a hidden
// first argument.  C linkage cannot return a C++ class, so the hidden out pointer is explicit.
struct InferredHeld;
typedef boost::shared_ptr<InferredHeld> Shared_0061f730;

extern "C" void fn_0061f730(Shared_0061f730* out, boost::any* operand)
{
    Shared_0061f730* held = boost::any_cast<Shared_0061f730>(operand);
    if (!held)
        boost::throw_exception(boost::bad_any_cast());
    new (out) Shared_0061f730(*held);
}

extern "C" int __fastcall fn_00540ed0(void* self, int unusedEdx, int a1);

namespace Wml {
template <class Real> class ConvexHull2 {
public:
    struct SortedVertex {
        bool operator!=(const SortedVertex& rhs) const;
    };
};

// INFERRED: operator!= is !(*this == rhs); fn_00540ed0 is operator==.
template <>
bool ConvexHull2<float>::SortedVertex::operator!=(const SortedVertex& rhs) const
{
    return !(fn_00540ed0((void*)this, 0, (int)&rhs) & 0xFF);
}
}

struct Fn541090Self {
    int field0;
    int field4; // INFERRED: only member touched, cleared at +4
};

extern "C" void __fastcall fn_00541090(Fn541090Self* self, int unusedEdx)
{
    // INFERRED: the original has a never-taken `xor eax,eax; jne self` loop
    // (likely an assert/debug stub). Not reproduced here.
    self->field4 = 0;
}
