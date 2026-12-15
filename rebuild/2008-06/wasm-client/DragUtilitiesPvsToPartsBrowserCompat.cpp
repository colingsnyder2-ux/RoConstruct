// Browser-only narrow closure for DragUtilities::pvsToParts + PartInstance::findParts.
//
// No recovered native-classes unit defines these two. Recovered bodies are used
// verbatim:
//  * DragUtilities::pvsToParts (donor tools/rbxgs/Client/App/tool/DragUtilities.cpp):
//      for each PVInstance*: PartInstance::findParts(pv, parts);
//  * PartInstance::findParts (recovered PartInstanceProperties.cpp; that unit
//    cannot link in browser due to SimBody/Cofm/Body/Point redefinition):
//      if (PartInstance* part = dynamic_cast<PartInstance*>(instance))
//          parts.push_back(shared_from(part));
//      for each child: findParts(child, parts);
// Only these currently-missing symbols are provided; nothing is redefined.
#include <vector>

#include "boost/shared_ptr.hpp"
#include "boost/weak_ptr.hpp"

#include "tool/DragUtilities.h"
#include "v8tree/Instance.h"
#include "v8datamodel/PVInstance.h"
#include "v8datamodel/PartInstance.h"

namespace RBX
{
	void PartInstance::findParts(Instance* instance, std::vector<boost::weak_ptr<PartInstance>>& parts)
	{
		if (PartInstance* part = dynamic_cast<PartInstance*>(instance))
			parts.push_back(shared_from(part));

		for (size_t i = 0; i < instance->numChildren(); i++)
		{
			findParts(instance->getChild(i), parts);
		}
	}

	void DragUtilities::pvsToParts(const std::vector<PVInstance*>& pvInstances, std::vector<boost::weak_ptr<PartInstance>>& parts)
	{
		for (size_t i = 0; i < pvInstances.size(); i++)
		{
			PartInstance::findParts(pvInstances[i], parts);
		}
	}
}
