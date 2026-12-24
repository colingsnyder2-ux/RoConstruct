// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// INFERRED: std::allocator<boost::function_base> (boost default) over the byte-identical [('ctor', 'functionN', 'void')]
#include <string>
#include <vector>
#include <boost/shared_ptr.hpp>
#include <boost/bind.hpp>
#include <boost/function.hpp>
#include <boost/signals/slot.hpp>
#include <boost/thread/tss.hpp>
#include "reflection/signal.h"
#include "v8tree/Instance.h"
typedef RBX::Reflection::SignalDescImpl<1, void(boost::shared_ptr<RBX::Instance>)>::GenericSlotAdapter F;
