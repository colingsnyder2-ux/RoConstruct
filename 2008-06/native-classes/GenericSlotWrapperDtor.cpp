// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/_scratch_signal
// Reflection::GenericSlotWrapper::~GenericSlotWrapper: the 2008 exe calls the shared empty `ret` body 0047d410 (ICF with the other
// empty destructors) from TGenericSlotWrapper's destructor 0061f900.
// GenericSlotWrapper is __declspec(novtable) in the exe (bare `ret` destructor): native-headers/_scratch_signal/reflection/signal.h is the
// read-only signal.h plus that attribute.
#include "reflection/signal.h"

namespace RBX { namespace Reflection {
GenericSlotWrapper::~GenericSlotWrapper() {}
}}
