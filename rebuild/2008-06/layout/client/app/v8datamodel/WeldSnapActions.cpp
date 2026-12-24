// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "StandardVerbs.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Selection.h"
#include "Network/Players.h"
#include "util/Sound.h"
#include <stdexcept>
#include <boost/bind.hpp>
#include "Network/Client2008.h"
#include "Network/Server2008.h"

namespace RBX
{
	inline const Name& Verb::getName() const
	{
		return name;
	}

	void recordCameraHistory(const char*, const Instance*);
	void weldInstance(boost::shared_ptr<Instance>);
	void snapInstance(boost::shared_ptr<Instance>);

	static __declspec(noinline) void checkRunPermissions(Instance* instance)
	{
		if (Network::Client::clientIsPresent(instance, true) && !Network::Server::serverIsPresent(instance, true))
		{
			std::string message("Insufficinet permissions");
			throw std::runtime_error(message);
		}
	}

}
