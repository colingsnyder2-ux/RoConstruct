// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/Visit.h"
#include "util/Http.h"
#include <boost/thread.hpp>
#include "v8datamodel/ClickDetector.h"
#include "v8datamodel/Explosion.h"
#include "v8datamodel/FlagStand.h"
#include "v8datamodel/FlagStandService.h"
#include "v8datamodel/ForceField.h"
#include "v8datamodel/GeometryService.h"
#include "v8datamodel/BodyMovers.h"
#include "v8datamodel/Rocket.h"
#include "v8datamodel/Value.h"
#include "v8datamodel/DebrisService.h"
#include "v8datamodel/Seat.h"
#include "v8datamodel/Sparkles.h"
#include "util/Object.h"
#include <string>
#include "reflection/Metadata.h"
#include "reflection/reflection.h"
#include "v8datamodel/JointInstance.h"
#include "reflection/reflection.inl"

namespace RBX
{
	namespace Reflection
	{
		// N=2 ctor #1 (reflection.h declares it, no shared header defines it; same body as AppLeaves2008DHTMLWindow.cpp).
		template<typename Class, typename Function>
		BoundFuncDesc<Class, Function, 2>::BoundFuncDesc(
		    typename BoundFuncDesc<Class, Function, 2>::FunctionSig function, const char* name, const char* arg1Name,
		    const char* arg2Name, Security security)
		    : FuncDesc<Class>(name, security),
		      function(function),
		      default1(),
		      default2()
		{
			declareSignature(arg1Name, arg2Name);
		}
	}
}

// INFERRED: security value 4 is pushed by the initializers 007f5ba0 / 007f5bd0 / 007f5c00; function.h names only 0 and 1.
static RBX::Reflection::BoundFuncDesc<RBX::Visit, void(std::string), 1> UploadUrlFunction(
    &RBX::Visit::setUploadUrl, "SetUploadUrl", "url", (RBX::Reflection::FunctionDescriptor::Security)4);
static RBX::Reflection::BoundFuncDesc<RBX::Visit, std::string(void), 0> getUploadUrl(
    &RBX::Visit::getUploadUrl, "GetUploadUrl", (RBX::Reflection::FunctionDescriptor::Security)4);
static RBX::Reflection::BoundFuncDesc<RBX::Visit, void(std::string, int), 2> desc_setPing(
    &RBX::Visit::setPing, "SetPing", "pingUrl", "interval", (RBX::Reflection::FunctionDescriptor::Security)4);

// 007f5c40 (5 bytes): `jmp fn_005c8b00`.
// Original assembly (roc native-asm 2008-06 007f5c40):
//     007f5c40  jmp 0x5c8b00  ; fn_005c8b00 [unit? RBX::LaserTool]
// The wrapper's destructor label (??1BallBallContact@RBX@@UAE@XZ) is an INFERRED
// name and is inconsistent with the real target: 005c8b00 is a 86-byte static
// singleton/critical-section getter (returns 0x9796d4 after InitializeCriticalSection),
// not a destructor.  INFERRED: the forwarder name sub_007f5c40 and the target
// prototype name sub_005c8b00 are placeholders; identity is carried by the jump
// relocation to the original target.  No class/struct/union/extern variable is
// defined here (owner rule).
void* sub_005c8b00();

void* sub_007f5c40()
{
	return sub_005c8b00();
}

// 005c4710: forwarding thunk generated from its proven jump target

// INFERRED: 005c4710 is a 5-byte jump to RBX::FactoryProduct<class RBX::Visit,class RBX::Instance,RBX::sVisit>::~FactoryProduct<class RBX::Visit,class RBX::Instance,RBX::sVisit>: the destructor of a derived class with nothing of its own to destroy; the class name is a placeholder.
struct __declspec(novtable) Thunk_005c4710 : RBX::FactoryProduct<class RBX::Visit, class RBX::Instance, RBX::sVisit>
{
	~Thunk_005c4710();
};

Thunk_005c4710::~Thunk_005c4710() {}

namespace RBX
{
	namespace
	{
		// INFERRED: the original inlines Http's constructor and destructor; the destructor is out of line in
		// the header, so this file-local mirror of the Http layout (two std::string members at offsets 0 and
		// 0x1c, no vtable) is used instead, and Http::get is called through a cast.
		struct PingHttp
		{
			std::string url;
			std::string extra;

			PingHttp(const std::string& u) : url(u), extra() {}
		};
	}

	worker_thread::work_result Visit::ping(std::string url, int interval)
	{
		try
		{
			std::string message;
			PingHttp h(url);
			reinterpret_cast<Http*>(&h)->get(message);
		}
		catch (...)
		{
			// INFERRED: the 2008 handler is an empty catch(...) that resumes at 005c464b (no failure message)
		}

		boost::xtime xt;
		boost::xtime_get(&xt, boost::TIME_UTC);

		xt.sec += interval;

		boost::thread::sleep(xt);

		return worker_thread::more;
	}

	// Template members the shared headers only declare (same definitions as ClickDetector.cpp / Team.cpp).

	Visit::Visit() : uploadUrl("NoVisit")
	{
		setName("Visit");
	}

	Visit::~Visit() {}

	void Visit::setPing(std::string url, int interval)
	{
		if (url != "")
		{
			pingThread.reset(new worker_thread(boost::bind(&Visit::ping, url, interval), "rbx_visit"));
		}
		else
		{
			pingThread.reset();
		}
	}
}
