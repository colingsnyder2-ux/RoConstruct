// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// 2008-06 subchat_2 recoveries (inactive). 00578790: Instance "ChildAdded"-style signal ctor.
#include "v8tree/Instance.h"
#include "reflection/signal.h"

template RBX::Reflection::SignalDesc<RBX::Instance, void(boost::shared_ptr<RBX::Instance>, const RBX::Reflection::PropertyDescriptor*)>::SignalDesc(const char*, const char*, const char*);
