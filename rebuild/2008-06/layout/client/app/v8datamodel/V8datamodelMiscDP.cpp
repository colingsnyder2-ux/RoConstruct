// =============================================================================
// JointInstance__BoostFunctionBindCtors2008.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/JointInstance__BoostFunctionBindCtors2008.cpp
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

#include <boost/bind.hpp>
#include <boost/function.hpp>
#include <boost/shared_ptr.hpp>
#include "util/Name.h"
#include "util/boost.hpp"
#include "v8datamodel/Visit.h"
#include "Network/Replicator2008.h"
#include "reflection/reflection.h"

typedef std::allocator<boost::function_base> Fn0Alloc;
typedef RBX::worker_thread::work_result WorkResult;
typedef std::string Str;
// Visit::setPing: boost::bind(&Visit::ping, url, interval)
typedef boost::_bi::bind_t<WorkResult, WorkResult (*)(Str, int),
	boost::_bi::list2<boost::_bi::value<Str>, boost::_bi::value<int> > > PingCall;
typedef boost::_bi::bind_t<WorkResult, WorkResult (*)(Str), boost::_bi::list1<boost::_bi::value<Str> > > StrCall;

// Replicator: boost::bind(&Replicator::member, this, instance, _1)
typedef boost::_bi::bind_t<void,
	boost::_mfi::mf2<void, RBX::Network::Replicator, boost::shared_ptr<RBX::Instance>, const RBX::Reflection::PropertyDescriptor*>,
	boost::_bi::list3<boost::_bi::value<RBX::Network::Replicator*>, boost::_bi::value<boost::shared_ptr<RBX::Instance> >,
		boost::arg<1> > > ReplCall;

namespace boost
{
#define FN0_DECL(R, B) template<> template<> function0<R, Fn0Alloc>::function0(B, int) throw();
#define FN0_DEF(R, B) template<> template<> function0<R, Fn0Alloc>::function0(B target, int) throw() : function_base() { this->assign_to(target); }
FN0_DECL(WorkResult, PingCall)
FN0_DECL(WorkResult, StrCall)
template<> template<>
function<void(const RBX::Reflection::PropertyDescriptor*), std::allocator<void> >::function(ReplCall, int);
template<> template<>
function<void(const RBX::Reflection::PropertyDescriptor*), std::allocator<void> >::function(ReplCall target, int)
	: function1<void, const RBX::Reflection::PropertyDescriptor*, std::allocator<void> >(target) {}
}

// Flag.h last: its includes instantiate function0<void>, which would refuse the earlier declarations.
#include "v8datamodel/Flag.h"
typedef boost::_bi::bind_t<void, boost::_mfi::mf0<void, RBX::Flag>,
	boost::_bi::list1<boost::_bi::value<boost::shared_ptr<RBX::Flag> > > > FlagCall0;
namespace boost
{
FN0_DECL(void, FlagCall0)
FN0_DEF(void, FlagCall0)
}
