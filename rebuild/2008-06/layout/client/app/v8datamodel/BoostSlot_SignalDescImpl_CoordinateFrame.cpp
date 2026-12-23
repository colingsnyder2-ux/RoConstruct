// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// INFERRED: std::allocator<void> (signal path: caller 00639d10) over the byte-identical [('ctor', 'functionN', 'fb')]
#include <string>
#include <vector>
#include <boost/shared_ptr.hpp>
#include <boost/bind.hpp>
#include <boost/function.hpp>
#include <boost/signals/slot.hpp>
#include <boost/thread/tss.hpp>
#include "reflection/signal.h"
#include "G3D/CoordinateFrame.h"
typedef RBX::Reflection::SignalDescImpl<1, void(G3D::CoordinateFrame)>::GenericSlotAdapter F;
