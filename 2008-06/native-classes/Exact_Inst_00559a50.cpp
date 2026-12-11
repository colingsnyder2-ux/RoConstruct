// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// Same template as 00636370: SignalDescImpl<1, void(arg)>::GenericSlotAdapter::operator() stores
// boost::any::holder<arg>'s vftable. Here arg = const RBX::Reflection::PropertyDescriptor*.
#include "reflection/signal.h"
#include "reflection/reflection.h"
#include <boost/any.hpp>
#include <vector>

template class RBX::Reflection::SignalDescImpl<1, void(RBX::Reflection::PropertyDescriptor const*)>::GenericSlotAdapter;
