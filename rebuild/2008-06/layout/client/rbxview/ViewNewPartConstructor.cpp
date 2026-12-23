// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#undef OGRE_NONCLIENT_BUILD
#define CHUNK_HEADER_INLINES_SORT_VALUE
#define NOMINMAX
#include "ViewNew/PartChunk.h"
#include "RenderLib/ViewBase2008.h"
#include "v8datamodel/PartInstance.h"
#include <boost/bind.hpp>

namespace RBX
{
	namespace ViewNew
	{
		Part::Part(const boost::shared_ptr<PartInstance>& partInstance, ViewBase* view)
		    : PartChunk(0.0f, partInstance, view)
		{
			if (partInstance->getCanAggregate())
			{
				view->sceneManager->setSleeping(this, true);
				if (getSortValue() < 1.0f)
					setSortValue(0.0f);
			}
			else if (getSortValue() < 0.5f)
				setSortValue(0.5f);
			if (partInstance)
				partInstance->Notifier<PartInstance, CanAggregateChanged>::addListener(this);
			connection =
			    PartInstance::event_OutfitChanged.connect(partInstance.get(), boost::bind(&Part::invalidate, this), 10);
			invalidateMesh();
			invalidateMaterial();
		}
	}
}
