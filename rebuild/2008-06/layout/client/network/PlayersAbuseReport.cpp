// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// INFERRED: Settings = G3D::Array<Vector4> (12-byte core, copied by 00496ef0) + two bool flags at +0xc/+0xd; empty inline dtors
// INFERRED: 00499430 is cdecl, returns a 0x20-byte pair through a hidden pointer; 004984d0 takes that pair by value (ret 0x20).
// INFERRED: the byte at 0x970298 is a TU-static (read-only flag argument); an extern global compiles to different scheduling.
#include "Network/Players.h"
#include <boost/bind.hpp>

struct Core
{
	unsigned char data[12];
	Core(const Core&);
}; // G3D::Array<Vector4>

#pragma comment(linker, "/alternatename:??0Core@@QAE@ABU0@@Z=?_copy@?$Array@VVector4@G3D@@@G3D@@AAEXABV12@@Z")

struct Settings : Core
{
	bool first;
	bool second;

	~Settings() {}
};

struct Result
{
	unsigned char data[32];
	Result(const Result&);

	~Result() {}
};

struct B1
{
};

struct B2
{
};

struct __multiple_inheritance Players : B1, B2
{
	void apply(Settings & s);
	void consume(Result r);
	void callback(); // 004974f0 (AutoRecover_004974f0.cpp)
};

#pragma comment(linker, "/alternatename:?consume@Players@@QAEXUResult@@@Z=?run@fn_004984d0_Holder@@QAEXHHPAX0HHHH@Z")
#pragma comment(linker, "/alternatename:?callback@Players@@QAEXXZ=_fn_004974f0@12")
static unsigned char g_00970298;
extern "C" Result __cdecl fn_00499430(void (Players::*cb)(), Players* self, unsigned char flag, Settings arg);

void Players::apply(Settings& s)
{
	s.first = true;
	consume(fn_00499430(&Players::callback, this, g_00970298, s));
}

namespace RBX
{
	namespace Network
	{
		AbuseReporter::AbuseReporter(std::string abuseUrl) : _data(new data())
		{
			requestProcessor.reset(
			    new worker_thread(boost::bind(&AbuseReporter::processRequests, _data, abuseUrl), "rbx_abusereporter"));
		}
	}
}
