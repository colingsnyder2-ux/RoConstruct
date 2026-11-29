// =============================================================================
// AutoRecover_0049b810.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0049b810.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include <boost/shared_ptr.hpp>

// INFERRED: minimal stand-in for boost::any; only the templated operator= is needed.
namespace boost
{
    class any {
    public:
        template<class T> any& operator=(const T& rhs);
        void* content;
    };
}

namespace RBX
{
    class Instance;
    namespace Reflection
    {
        class Type {
        public:
            template<class T> static const Type& singleton();
        };
        struct Value {
            const Type* type;
            boost::any  value;
            template<class T> T& convert();
            // INFERRED: inline setter storing type then value
            template<class T> void set(const T& v)
            {
                type = &Type::singleton<T>();
                value = v;
            }
        };
    }
}

using RBX::Instance;
using RBX::Reflection::Value;
using RBX::Reflection::Type;

// INFERRED: target object type; the bound method takes and returns shared_ptr<Instance> by value.
struct ObjThis {
    boost::shared_ptr<Instance> method(boost::shared_ptr<Instance> a);
};
typedef boost::shared_ptr<Instance> (ObjThis::*InstFn)(boost::shared_ptr<Instance>);

// INFERRED: member-function descriptor with the method pointer at +0x38 and this-adjust at +0x3c
struct MemberFnDesc {
    char       pad[0x38];
    InstFn     fn;
    int        thisAdjust;
};

extern "C" void __fastcall fn_0049b810(MemberFnDesc* self, int unusedEdx, char* obj, Value* result, Value* arg)
{
    result->set(((ObjThis*)(obj + self->thisAdjust)->*(self->fn))(arg->convert< boost::shared_ptr<Instance> >()));
}
