// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <string>
#include <vector>
#include <boost/shared_ptr.hpp>
#include <boost/bind.hpp>
#include <boost/function.hpp>
#include <boost/signals/slot.hpp>
#include <boost/thread/tss.hpp>
#include "v8tree/Instance.h"
// INFERRED: std::allocator<void> (signal path: caller 004b5db0) over the byte-identical [('ctor', 'functionN', 'fb')]
#include "reflection/signal.h"
typedef RBX::Reflection::SignalDescImpl<2,
    void(std::basic_string<char, std::char_traits<char>, std::allocator<char> >, bool)>::GenericSlotAdapter F;
