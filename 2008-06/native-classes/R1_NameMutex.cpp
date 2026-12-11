// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// R1 native: 005e0690 RBX::Name::mutex() (23 B; the exe's ICF'd getClassName<Lighting> address). Body from the server-exact rbxgs util/Name.cpp.
#include "util/Name.h"
#include <boost/thread/once.hpp>

// intentionally outside of the RBX namespace
boost::once_flag flag = BOOST_ONCE_INIT;

boost::mutex& moo2()
{
	static boost::mutex mutex2;
	return mutex2;
}

void initMoo()
{
	moo2();
}

namespace RBX
{
	boost::mutex& Name::mutex()
	{
		boost::call_once(initMoo, flag);
		return moo2();
	}
}
