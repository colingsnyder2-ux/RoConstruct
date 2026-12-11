// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
#include <new>
#include <typeinfo>
#include <boost/any.hpp>
#include <boost/shared_ptr.hpp>

// INFERRED: boost::any layout from the target: the first word is a holder vtable
// whose +4 entry is type(); the held value starts at holder+4.
struct Held_0061f730 { int unused; };
struct AnyVtable_0061f730 {
    void* dtor;
    const std::type_info& (__thiscall *type)(const void* self);
    void* clone;
};
struct Any_0061f730 { AnyVtable_0061f730* content; };
typedef boost::shared_ptr<Held_0061f730> Shared_0061f730;

// INFERRED: empty local with a destructor to reproduce the target's C++ EH frame.
struct EHGuard_0061f730 { ~EHGuard_0061f730() {} };

extern "C" void* fn_0061f730(void* out, Any_0061f730* operand)
{
    EHGuard_0061f730 guard;
    const std::type_info* ti;
    if (operand) {
        if (operand->content)
            ti = &operand->content->type(operand);
        else
            ti = &typeid(void);
    } else {
        goto roc_bad_cast;
    }

    if (!(*ti == typeid(Shared_0061f730)))
        goto roc_bad_cast;

    {
        char* held = (char*)operand->content + 4;
        new (out) Shared_0061f730(*reinterpret_cast<Shared_0061f730*>(held));
    }
    return out;

roc_bad_cast:
    boost::throw_exception(boost::bad_any_cast());
    return out;
}
