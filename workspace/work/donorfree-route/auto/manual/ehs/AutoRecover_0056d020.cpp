// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS
#include <typeinfo>

// INFERRED: unknown global at 0x00946340, treated as a type_info object.
extern "C" char g_00946340;

namespace RBX {
namespace Reflection {

// INFERRED: minimal local stand-in for Reflection::Type (size 16 taken from the analog).
class Type
{
protected:
    unsigned char data[16];
    Type(const char* name, const std::type_info& ti);
public:
    ~Type();
};

}
}

namespace {

// INFERRED: helper deriving from Type so the protected constructor is reachable.
struct TupleType : RBX::Reflection::Type
{
    TupleType()
        : RBX::Reflection::Type("Tuple",
            reinterpret_cast<const std::type_info&>(g_00946340))
    {
    }
};

}

// INFERRED: function-local static singleton returning the Tuple type object.
extern "C" const void* fn_0056d020()
{
    static TupleType instance;
    return &instance;
}
