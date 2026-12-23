// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// INFERRED: name onAppearanceLoaded is the toy caller's symbol (src/2008-06/00495380.cpp:136); identity of the real
#include "util/NativeContentProvider.h"
#include "util/RunStateOwner.h"
#include <boost/bind.hpp>
#include <boost/function.hpp>
#include <algorithm>
#include <vector>

void setAppearanceParent(boost::shared_ptr<RBX::Instance> parent, boost::shared_ptr<RBX::Instance> instance);

static void setAppearanceParents(boost::shared_ptr<RBX::Instance> character,
    boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance> > > instances)
{
	std::for_each(instances->begin(), instances->end(), boost::bind(&setAppearanceParent, character, _1));
}

void onAppearanceLoaded(boost::shared_ptr<RBX::Instance> character, boost::shared_ptr<RBX::RunService> runService,
    RBX::ContentProvider::RequestResult result,
    boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance> > > instances)
{
	if ((int)result == 1) // INFERRED: ContentProvider::Succeeded == 1 (binary compares against 1)
		runService->enqueueTask(boost::bind(&setAppearanceParents, character, instances));
}
