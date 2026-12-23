// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <boost/thread/mutex.hpp>

boost::mutex& __cdecl moo2()
{
	static boost::mutex m;
	return m;
}
