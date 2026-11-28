// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
#include <intrin.h>
#include <typeinfo>
#include <boost/any.hpp>

// INFERRED: boost::any layout from the target: the first word is a holder vtable
// whose +4 entry is type(); the held value starts at holder+4.
struct Held_0061f730 { void* px; void* pn; };
struct AnyVtable_0061f730 {
    void* dtor;
    const std::type_info& (__thiscall *type)(const void* self);
    void* clone;
};
struct Any_0061f730 { AnyVtable_0061f730* content; };
struct SharedPair_0061f730 { void* px; void* pn; };

extern "C" SharedPair_0061f730* fn_0061f730(
    SharedPair_0061f730* out, Any_0061f730* operand)
{
    const std::type_info* ti;
    if (operand) {
        if (operand->content)
            ti = &operand->content->type(operand);
        else
            ti = &typeid(void);
    } else {
        goto roc_bad_cast;
    }

    if (!(*ti == typeid(Held_0061f730)))
        goto roc_bad_cast;

    {
        SharedPair_0061f730* held =
            (SharedPair_0061f730*)((char*)operand->content + 4);
        out->px = held->px;
        out->pn = held->pn;
        if (held->pn)
            _InterlockedExchangeAdd((volatile long*)((char*)held->pn + 4), 1);
    }
    return out;

roc_bad_cast:
    boost::throw_exception(boost::bad_any_cast());
    return out;
}
