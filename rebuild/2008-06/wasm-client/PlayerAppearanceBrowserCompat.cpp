// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// RBX::Network::Player::loadCharacterAppearance 00495380 for the browser client (replaces the empty BrowserPlatformCompat stub).
// Body = the server-mined analog src/2008-06/00495380.cpp (100% match by king_originala), blocking branch, with the helper
// calls its own evidence names: Players::backendProcessing 00495eb0, removeCharacterAppearance 0048c3e0, split of
// characterAppearance on ";" (boost is_any_of 0048e620 / split 004952f0), per string ContentProvider::load 005628e0 of
// ContentId(string) (ctor 00615440) on create<ContentProvider>(this) 00465210, then std::for_each(instances,
// bind(&setAppearanceParent 0048a690, character, _1)) 0048d0f0.
// INFERRED: the non-blocking branch (loadCharacterAppearance(false): one asynchronous ContentProvider request per string whose
// completion 00492360 enqueues setAppearanceParents on the RunService) is run through the same blocking load here: the browser
// client's content is the local file system (rbxasset:// -> /content, /shareddata), so a request completes at once and the
// observable result (the appearance instances parented into the character) is the same.
#include "util/NativeContentProvider.h"   // first: renames the donor util/ContentProvider.h class (see PlayerCharacter.cpp)
#include "Network/Player.h"
#include "Network/Players.h"
#include "v8tree/Service.h"
#include "v8datamodel/ModelInstance.h"
#include <boost/bind.hpp>
#include <boost/algorithm/string.hpp>
#include <algorithm>
#include <stdexcept>
#include <string>
#include <vector>

void setAppearanceParent(boost::shared_ptr<RBX::Instance> parent, boost::shared_ptr<RBX::Instance> instance);   // 0048a690

void RBX::Network::Player::loadCharacterAppearance(bool /*blocking*/)
{
	if (!Players::backendProcessing(this, true))
		throw std::runtime_error("LoadCharacterAppearance can only be called by the backend server");
	removeCharacterAppearance();
	if (!character || characterAppearance.empty())
		return;
	std::vector<std::string> strings;
	boost::algorithm::split(strings, characterAppearance, boost::algorithm::is_any_of(";"), boost::algorithm::token_compress_off);
	std::vector<boost::shared_ptr<Instance> > instances;
	for (size_t i = 0; i < strings.size(); ++i)
	{
		if (strings[i].empty()) continue;
		ServiceProvider::create<ContentProvider>(this)->load(ContentId(strings[i]), instances);
	}
	std::for_each(instances.begin(), instances.end(), boost::bind(&setAppearanceParent, character, _1));
}
