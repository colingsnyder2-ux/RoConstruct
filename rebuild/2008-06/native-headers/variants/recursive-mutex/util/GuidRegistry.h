#pragma once
#include "util/Guid.h"
#include <boost/thread/recursive_mutex.hpp>
#include <map>

namespace RBX
{
	class Instance;

	struct GuidRegistry
	{
		std::map<Guid::Data, Instance*> tree;
		boost::recursive_mutex mutex;       // +0x20: 004ece90 calls the boost::recursive_mutex constructor; lock and unlock are boost's
		GuidRegistry();
	};
}
