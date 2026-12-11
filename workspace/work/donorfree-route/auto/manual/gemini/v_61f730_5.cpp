// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS
#include <new>
#include <boost/any.hpp>
#include <boost/shared_ptr.hpp>

// INFERRED: the element type of the shared_ptr is unknown; the type_info at 0x935980 identifies it.
struct InferredHeld;
typedef boost::shared_ptr<InferredHeld> Shared_0061f730;

// INFERRED: boost::any_cast<shared_ptr<T> >(any&) with a hidden out pointer (cdecl).
extern "C" void fn_0061f730(Shared_0061f730* out, boost::any* operand)
{
    new (out) Shared_0061f730(boost::any_cast<Shared_0061f730&>(*operand));
}
