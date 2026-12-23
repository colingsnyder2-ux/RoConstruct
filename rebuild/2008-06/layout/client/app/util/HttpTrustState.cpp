// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <boost/thread/once.hpp>

namespace RBX
{
	bool skipTrustCheck;
	boost::once_flag trustCheckOnce = BOOST_ONCE_INIT;
}
