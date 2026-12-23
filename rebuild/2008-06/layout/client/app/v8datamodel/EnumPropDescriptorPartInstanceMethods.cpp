// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "reflection/Metadata.h"
#include "reflection/reflection.h"
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/Hopper.h"
#include "util/Name.h"
#include <string>
#include <vector>
#include <boost/shared_ptr.hpp>
#include <boost/bind.hpp>
#include <boost/function.hpp>
#include <boost/signals/slot.hpp>
#include <boost/thread/tss.hpp>
#include "util/boost.hpp"

template RBX::Reflection::EnumPropDescriptor<class RBX::PartInstance,enum RBX::PartInstance::FormFactor>::EnumPropDescriptor(
	char const*,
	char const*,
	RBX::PartInstance::FormFactor (RBX::PartInstance::*)() const,
	void (RBX::PartInstance::*)(RBX::PartInstance::FormFactor),
	RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::PartInstance,enum RBX::PartInstance::FormFactor>::EnumPropDescriptor(
	char const*,
	char const*,
	RBX::PartInstance::FormFactor (RBX::PartInstance::*)() const,
	void (RBX::PartInstance::*)(RBX::PartInstance::FormFactor const&),
	RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::PartInstance,enum RBX::PartInstance::FormFactor>::EnumPropDescriptor(
	char const*,
	char const*,
	RBX::PartInstance::FormFactor (RBX::PartInstance::*)(),
	void (RBX::PartInstance::*)(RBX::PartInstance::FormFactor),
	RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::PartInstance,enum RBX::PartInstance::FormFactor>::EnumPropDescriptor(
	char const*,
	char const*,
	RBX::PartInstance::FormFactor (RBX::PartInstance::*)(),
	void (RBX::PartInstance::*)(RBX::PartInstance::FormFactor const&),
	RBX::Reflection::PropertyDescriptor::Functionality);

// INFERRED: std::allocator<boost::function_base> (boost default) over the byte-identical [('ctor', 'functionN', 'void')]

typedef boost::_bi::bind_t<RBX::worker_thread::work_result,RBX::worker_thread::work_result (*)(std::string),boost::_bi::list1<boost::_bi::value<std::string > > > F;
template boost::function0<RBX::worker_thread::work_result, std::allocator<boost::function_base> >::function0(
	F,
	boost::enable_if_c<(boost::type_traits::ice_not<(boost::is_integral<F>::value)>::value), int>::type);

typedef boost::_bi::bind_t<RBX::worker_thread::work_result,RBX::worker_thread::work_result (*)(std::string,int),boost::_bi::list2<boost::_bi::value<std::string >,boost::_bi::value<int> > > PingF;
template boost::function0<RBX::worker_thread::work_result, std::allocator<boost::function_base> >::function0(
	PingF,
	boost::enable_if_c<(boost::type_traits::ice_not<(boost::is_integral<PingF>::value)>::value), int>::type);

// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
template class RBX::Reflection::EnumPropDescriptor<class RBX::PartInstance,
    enum RBX::PartInstance::FormFactor>;
template void RBX::Name::callDoDeclare<RBX::sLegacyHopperService>();
