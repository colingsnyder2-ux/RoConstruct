// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast
// 2008-06 native file-local callback 00492360 of Network/Player.cpp (inactive until linked): the ContentProvider
// appearance-load completion that loadCharacterAppearance 00495380 binds (character, runService, _1, _2).
// INFERRED: name onAppearanceLoaded is the toy caller's symbol (src/2008-06/00495380.cpp:136); identity of the real
// static is unrecorded. Evidence 00492360: `cmp result,1; je` then boost::bind(0048d630, character, instances) ->
// boost::function<void()> (491da0) -> RunService::enqueueTask 00555900 (this = runService, ret 0x20); else only the
// by-value shared_ptrs are released. 0048d630 = std::for_each(instances, bind(&setAppearanceParent 0048a690,
// character, _1)) (body 0048d645..).
#include "util/NativeContentProvider.h"
#include "util/RunStateOwner.h"
#include <boost/bind.hpp>
#include <boost/function.hpp>
#include <algorithm>
#include <vector>

void setAppearanceParent(boost::shared_ptr<RBX::Instance> parent, boost::shared_ptr<RBX::Instance> instance);

// 0048d630
static void setAppearanceParents(boost::shared_ptr<RBX::Instance> character,
	boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance> > > instances)
{
	std::for_each(instances->begin(), instances->end(), boost::bind(&setAppearanceParent, character, _1));
}

// 00492360
void onAppearanceLoaded(boost::shared_ptr<RBX::Instance> character, boost::shared_ptr<RBX::RunService> runService,
	RBX::ContentProvider::RequestResult result, boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance> > > instances)
{
	if ((int)result == 1) // INFERRED: ContentProvider::Succeeded == 1 (binary compares against 1)
		runService->enqueueTask(boost::bind(&setAppearanceParents, character, instances));
}
