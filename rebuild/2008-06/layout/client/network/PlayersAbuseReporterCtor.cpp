// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "Network/Players.h"
#include <boost/bind.hpp>

namespace RBX
{
	namespace Network
	{
		AbuseReporter::AbuseReporter(std::string abuseUrl)
			: _data(new data())
		{
			requestProcessor.reset(
				new worker_thread(boost::bind(&AbuseReporter::processRequests, _data, abuseUrl), "rbx_abusereporter"));
		}
	}
}
