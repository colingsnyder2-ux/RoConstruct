// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS
#include <intrin.h>
#include <boost/any.hpp>

// INFERRED: boost::any_cast<shared_ptr-like class>(any&) returning by value through a hidden
// first argument.  C linkage cannot return a C++ class, so the hidden out pointer is explicit.
struct Held_0061f730 {
    void* px;
    void* pn;
    __forceinline Held_0061f730(const Held_0061f730& other) : px(other.px), pn(other.pn)
    {
        if (pn)
            _InterlockedExchangeAdd((volatile long*)((char*)pn + 4), 1);
    }
};

extern "C" void fn_0061f730(Held_0061f730* out, boost::any* operand)
{
    new (out) Held_0061f730(boost::any_cast<Held_0061f730&>(*operand));
}
