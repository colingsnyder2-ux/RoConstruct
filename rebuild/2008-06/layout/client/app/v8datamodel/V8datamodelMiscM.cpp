// 005e4010: explicit instantiation of the class the body at 005e4010 stores the vftable of (RTTI identity, twin_lane.py, no model)
#include "reflection/reflection.h"
#include "v8datamodel/JointInstance.h"

template class RBX::DescribedCreatable<class RBX::Glue,class RBX::JointInstance,RBX::sGlue>;
namespace RBX { template RBX::DescribedCreatable<class RBX::Glue,class RBX::JointInstance,RBX::sGlue>::DescribedCreatable(Joint*); }

// 005e4100: explicit instantiation of the class the body at 005e4100 stores the vftable of (RTTI identity, twin_lane.py, no model)
template class RBX::DescribedCreatable<class RBX::Rotate,class RBX::JointInstance,RBX::sRotate>;
namespace RBX { template RBX::DescribedCreatable<class RBX::Rotate,class RBX::JointInstance,RBX::sRotate>::DescribedCreatable(Joint*); }

// 005e41d0: explicit instantiation of the class the body at 005e41d0 stores the vftable of (RTTI identity, twin_lane.py, no model)
template class RBX::DescribedCreatable<class RBX::RotateP,class RBX::JointInstance,RBX::sRotateP>;
namespace RBX { template RBX::DescribedCreatable<class RBX::RotateP,class RBX::JointInstance,RBX::sRotateP>::DescribedCreatable(Joint*); }

// 005e42b0: explicit instantiation of the class the body at 005e42b0 stores the vftable of (RTTI identity, twin_lane.py, no model)
template class RBX::DescribedCreatable<class RBX::RotateV,class RBX::JointInstance,RBX::sRotateV>;
namespace RBX { template RBX::DescribedCreatable<class RBX::RotateV,class RBX::JointInstance,RBX::sRotateV>::DescribedCreatable(Joint*); }

// 005e43a0: explicit instantiation of the class the body at 005e43a0 stores the vftable of (RTTI identity, twin_lane.py, no model)
template class RBX::DescribedCreatable<class RBX::Motor,class RBX::JointInstance,RBX::sMotor>;
namespace RBX { template RBX::DescribedCreatable<class RBX::Motor,class RBX::JointInstance,RBX::sMotor>::DescribedCreatable(Joint*); }

// 005e4710: explicit instantiation of the class the body at 005e4710 stores the vftable of (RTTI identity, twin_lane.py, no model)
#include "v8world/WeldJoint.h"

namespace RBX {
Weld::Weld(Joint* joint) : DescribedCreatable<Weld, JointInstance, sWeld>(joint) { setName(sWeld); }
}
namespace RBX {
Weld::Weld() : DescribedCreatable<Weld, JointInstance, sWeld>(new WeldJoint()) { setName(sWeld); }
}


// INFERRED: allocator (called with 0x120) reached through a fixed-name extern.
extern "C" void* fn_006a0920(int size);

namespace RBX
{
	// INFERRED: Joints2008.h redefines RBX::Joint, so it is not included. GlueJoint is declared
	// locally with its real constructor symbol (??0GlueJoint@RBX@@QAE@XZ, 00646b60), left external.
	// The constructor is a real C++ function that may throw, so `new GlueJoint()` gets the
	// state -1 -> 0 -> -1 EH frame seen in the original.
	class GlueJoint
	{
	public:
		GlueJoint();
		static void* operator new(size_t)
		{
			return fn_006a0920(0x120);
		}
		static void operator delete(void*)
		{
		}
	};

	// 005e49a0: vendor JointInstance.cpp default constructor.
	// INFERRED: base ctor (005e4010) is DescribedCreatable<Glue, JointInstance, sGlue>(Joint*).
	Glue::Glue()
		: DescribedCreatable<Glue, JointInstance, sGlue>(reinterpret_cast<Joint*>(new GlueJoint()))
	{
	}
}

// 2008-06 native boost::function0 / boost::function constructors from bind_t (inactive), by value plus the SFINAE int:
//   00618ec0 Flag (boost::bind(&Flag::member, shared_ptr<Flag>), no EH frame in the original, hence throw());
//   004b44c0 Replicator property-changed slot (function<void(const PropertyDescriptor*)>);
//   005c4b20 Visit::setPing and 00427720 (work_result workers): the original bodies carry an EH frame for the by-value
//   std::string, which a member specialization with throw() cannot reproduce; both are plain explicit instantiations in
//   FunctorInst_00427720.cpp instead (batch 32), so their specializations were removed from this unit.
// Member specializations as in ContentProviderWorkerBinding.cpp. They are declared before any is defined: a definition
// instantiates function0<R>, after which a further declaration is refused (C2770), and worker_thread (util/boost.hpp)
// already instantiates function0<work_result>.
#include <boost/bind.hpp>
#include <boost/function.hpp>
#include <boost/shared_ptr.hpp>
#include "util/Name.h"
#include "util/boost.hpp"
#include "v8datamodel/Visit.h"
#include "Network/Replicator2008.h"

typedef std::allocator<boost::function_base> Fn0Alloc;
typedef RBX::worker_thread::work_result WorkResult;
typedef std::string Str;
// Visit::setPing: boost::bind(&Visit::ping, url, interval)
typedef boost::_bi::bind_t<WorkResult, WorkResult (*)(Str, int),
	boost::_bi::list2<boost::_bi::value<Str>, boost::_bi::value<int> > > PingCall;
// 00427720: boost::bind(&fn, string)
typedef boost::_bi::bind_t<WorkResult, WorkResult (*)(Str), boost::_bi::list1<boost::_bi::value<Str> > > StrCall;

// Replicator: boost::bind(&Replicator::member, this, instance, _1)
typedef boost::_bi::bind_t<void,
	boost::_mfi::mf2<void, RBX::Network::Replicator, boost::shared_ptr<RBX::Instance>, const RBX::Reflection::PropertyDescriptor*>,
	boost::_bi::list3<boost::_bi::value<RBX::Network::Replicator*>, boost::_bi::value<boost::shared_ptr<RBX::Instance> >,
		boost::arg<1> > > ReplCall;

namespace boost {
#define FN0_DECL(R, B) template<> template<> function0<R, Fn0Alloc>::function0(B, int) throw();
#define FN0_DEF(R, B) template<> template<> function0<R, Fn0Alloc>::function0(B target, int) throw() : function_base() { this->assign_to(target); }
// 005c4b20 / 00427720: declared here only so that the specialization below still parses (removing these two
// declarations gives C2770 / C2910 on it); their bodies are the explicit instantiations of FunctorInst_00427720.cpp.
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
namespace boost {
FN0_DECL(void, FlagCall0)
FN0_DEF(void, FlagCall0)
}
