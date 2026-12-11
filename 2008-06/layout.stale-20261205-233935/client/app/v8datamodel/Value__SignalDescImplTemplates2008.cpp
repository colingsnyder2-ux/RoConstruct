// =============================================================================
// Value__SignalDescImplTemplates2008.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/Value__SignalDescImplTemplates2008.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "reflection/signal.h"
#include "reflection/property.h"
#include "v8datamodel/BrickColor.h"
#include "v8tree/Instance.h"
#include <G3D/CoordinateFrame.h>
#include <G3D/Color3.h>
#include <string>
#include <vector>

namespace RBX
{
	namespace Reflection
	{
		template<class S>
		void SignalDescImpl<2, S>::GenericSlotAdapter::operator()(
			typename boost::function_traits<S>::arg1_type a, typename boost::function_traits<S>::arg2_type b)
		{
			std::vector<boost::any> args(2);
			args[0] = a;
			args[1] = b;
			wrapper->execute(args);
		}
	}
}

using namespace RBX;
using namespace RBX::Reflection;
typedef boost::shared_ptr<Instance> InstancePtr;

#define ADAPTER1(T) template void SignalDescImpl<1, void(T)>::GenericSlotAdapter::operator()(T);
ADAPTER1(std::string)               // 0041b5a0
ADAPTER1(InstancePtr)               // 0049a770
ADAPTER1(double)                    // 00636430
ADAPTER1(G3D::Vector3)              // 006364f0
ADAPTER1(G3D::CoordinateFrame)      // 006365c0
ADAPTER1(G3D::Color3)               // 00636670
ADAPTER1(BrickColor)                // 00636740
template void SignalDescImpl<2, void(std::string, InstancePtr)>::GenericSlotAdapter::operator()(std::string, InstancePtr); // 00491090
template void SignalDescImpl<2, void(std::string, bool)>::GenericSlotAdapter::operator()(std::string, bool);               // 004b35e0
template void SignalDescImpl<2, void(InstancePtr, const PropertyDescriptor*)>::GenericSlotAdapter::operator()(
	InstancePtr,
	const PropertyDescriptor*); // 00578670
template void SignalDescImpl<2, void(std::string, int)>::fire(SignalSource*, std::string, int);                            // 004b6040

template class boost::signal3<void,std::basic_string<char,std::char_traits<char>,std::allocator<char> >,int,std::basic_string<char,std::char_traits<char>,std::allocator<char> >,boost::last_value<void>,int,std::less<int>,boost::function<void __cdecl(std::basic_string<char,std::char_traits<char>,std::allocator<char> >,int,std::basic_string<char,std::char_traits<char>,std::allocator<char> >),std::allocator<void> > >;
