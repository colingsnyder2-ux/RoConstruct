// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS /fp:fast
// 004b5f40 hand-written: RBX::Reflection::SignalDescImpl<0, void(void)>::fire(SignalSource*) instantiation (template mode).
#include <vector>
#include <string>
#include <boost/shared_ptr.hpp>
#include <boost/any.hpp>
#include "reflection/signal.h"

template void RBX::Reflection::SignalDescImpl<0, void(void)>::fire(RBX::Reflection::SignalSource*);
