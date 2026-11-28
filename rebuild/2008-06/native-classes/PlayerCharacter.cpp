// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// 2008-06 native RBX::Network::Player character/backpack methods (inactive; Network/Player.cpp unit). Not in any
// build list. Layout and the other Player rows: native-headers/Network/Player.h, native-classes/NetworkPlayer.cpp and
// AppUnit480_2008Player*.cpp. Player::getTeamColor 00445260 is the Network/Player.h in-class inline (ICF), not here.
//
// Evidence (2008-06 Roblox.exe):
// - rebuildBackpack 004925c0: Players::backendProcessing 00495eb0 (this, true), else std::runtime_error 00409d50
//   with the literal 00821cac "rebuildBackpack can only be called by the backend server"; Instance::
//   findFirstChildOfType<Backpack> 0048bb80 out of line, setParent 0055a8f0 (NULL); Creatable<Instance>::
//   create<Backpack> 0048bc20 copied into a shared_ptr<Instance>; setParent(this); ServiceProvider::
//   find<StarterPackService>(const Instance*) 00491ef0 (tail jump to find<StarterPackService>() const 00490d70;
//   create<StarterPackService>() const 004b3960 calls 00490d70 first); Instance::numChildren 0048ae20 (out of line) and the
//   children vector (+0x108, checked operator[]); Instance::clone 00559350; setParent(backpack).
#include "util/NativeContentProvider.h"   // first: renames the donor util/ContentProvider.h class (RocketToolProjectile.cpp pattern)
#include "Network/Player.h"
#include "Network/Players.h"
#include "v8tree/Service.h"
#include "v8datamodel/Backpack.h"
#include "v8datamodel/Hopper.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/ModelInstance.h"
#include "v8datamodel/SpawnerService.h"
#include "humanoid/Humanoid2008.h"
#include "util/RunStateOwner.h"   // RunService::enqueueTask for the appearance callback 00492360
#include <boost/bind.hpp>
#include <algorithm>
#include <stdexcept>

// 0048a670 ?addChild@@YAXABV?$shared_ptr@VModelInstance@RBX@@@boost@@ABV?$shared_ptr@VInstance@RBX@@@2@@Z: defined in
// AppUnit480_2008Player.cpp (same Network/Player.cpp unit); declared here for loadCharacter's boost::bind.
void addChild(const boost::shared_ptr<RBX::ModelInstance>& parent, const boost::shared_ptr<RBX::Instance>& child);
// 004899b0 ?setAppearanceParentNull@@YAXPAVInstance@RBX@@@Z: defined in AppUnit480_2008Player.cpp (same Network/Player.cpp
// unit); declared here for removeCharacterAppearance's for_eachChild.
void setAppearanceParentNull(RBX::Instance* instance);
// 0048a690 ?setAppearanceParent@@YAXV?$shared_ptr@VInstance@RBX@@@boost@@0@Z: defined in AppUnit480_2008Player.cpp (same
// Network/Player.cpp unit); declared here for loadCharacterAppearance's boost::bind.
void setAppearanceParent(boost::shared_ptr<RBX::Instance> parent, boost::shared_ptr<RBX::Instance> instance);

// 0048d0f0 (registry placeholder func_0048d0f0): std::for_each over the appearance vector<shared_ptr<Instance> > with
// boost::bind(&setAppearanceParent, character, _1) (donor Network/Player.cpp loadCharacterAppearance; character is
// the shared_ptr<ModelInstance> at +0x170). Its caller 00495380 loadCharacterAppearance is still parked (below), so
// this unit emits the instance by explicit instantiation: each element and the bound character are copied by value
// (two lock xadd copies per call through the function pointer), then the functor is returned and its copy released.
typedef boost::_bi::bind_t<void, void (*)(boost::shared_ptr<RBX::Instance>, boost::shared_ptr<RBX::Instance>),
	boost::_bi::list2<boost::_bi::value<boost::shared_ptr<RBX::ModelInstance> >, boost::arg<1> > > SetAppearanceParentBinder;
template SetAppearanceParentBinder std::for_each(std::vector<boost::shared_ptr<RBX::Instance> >::iterator,
	std::vector<boost::shared_ptr<RBX::Instance> >::iterator, SetAppearanceParentBinder);

// Asynchronous branch of loadCharacterAppearance 00495380 (file-local helpers of the Network/Player.cpp unit; names
// INFERRED, the registry has only placeholders). Types from the binary RTTI: the boost::function managers 0048d5b0
// (typeid 009354a8: bind_t<void, void(*)(shared_ptr<Instance>, shared_ptr<vector<shared_ptr<Instance> > >),
// list2<value<shared_ptr<Instance> >, value<shared_ptr<vector<...> > > > >) and 0048e470 (typeid 00935650:
// bind_t<void, void(*)(shared_ptr<Instance>, shared_ptr<RunService>, ContentProvider::RequestResult,
// shared_ptr<vector<...> >), list4<value<shared_ptr<ModelInstance> >, value<shared_ptr<RunService> >, _1, _2> >).
typedef std::vector<boost::shared_ptr<RBX::Instance> > AppearanceInstances;

// 0048d630 (placeholder func_0048d630; its address is bound by the 00492360 bind below): parents every loaded
// appearance instance to the character: bind(&setAppearanceParent 0048a690, character, _1) 0048cc00, then
// std::for_each 0048d0f0 over the vector with checked begin/end iterators.
void setAppearanceParents(boost::shared_ptr<RBX::Instance> character, boost::shared_ptr<AppearanceInstances> instances)
{
	std::for_each(instances->begin(), instances->end(), boost::bind(&setAppearanceParent, character, _1));
}

// 00492360 (placeholder func_00492360; ContentProvider callback bound by 0048d200 in 00495380): when the request
// succeeded (cmp result, 1: RBX::Succeeded of util/ContentRequest.h), hands setAppearanceParents to the run service
// as a task: bind 0048caa0, boost::function<void()> ctor 00491da0, RunService::enqueueTask 00555900.
void onCharacterAppearanceLoaded(boost::shared_ptr<RBX::Instance> character, boost::shared_ptr<RBX::RunService> runService,
	RBX::ContentProvider::RequestResult result, boost::shared_ptr<AppearanceInstances> instances)
{
	// The binary lays the failure path out first and tail-merges it into the argument releases (early return).
	if (result != static_cast<RBX::ContentProvider::RequestResult>(RBX::Succeeded))
		return;
	runService->enqueueTask(boost::bind(&setAppearanceParents, character, instances));
}

namespace RBX
{
	namespace Network
	{
		// 004925c0
		void Player::rebuildBackpack()
		{
			if (!Players::backendProcessing(this, true))
				throw std::runtime_error("rebuildBackpack can only be called by the backend server");

			while (Backpack* r = findFirstChildOfType<Backpack>())
			{
				r->setParent(NULL);
			}

			boost::shared_ptr<Instance> backpack = Creatable<Instance>::create<Backpack>();
			backpack->setParent(this);

			if (StarterPackService* starterPack = ServiceProvider::find<StarterPackService>(this))
			{
				for (size_t i = 0; i < starterPack->numChildren(); i++)
				{
					boost::shared_ptr<Instance> copy = starterPack->getChild(i)->clone();
					copy->setParent(backpack.get());
				}
			}
		}

		// 004957a0 ?loadCharacter@Player@Network@RBX@@QAEX_N@Z (registry, 1365 B).
		// Evidence: ServiceProvider::find<Workspace>(this) 00491e50, else runtime_error 008223f4; backendProcessing
		// (this, true), else 008223bc; ContentId::fromAssets(const char*) 0055bd80 "fonts\\character.rbxm" 008223a4,
		// ServiceProvider::create<ContentProvider>(this) 00465210, ContentProvider::load 005628e0; size != 1 and a
		// failed shared_dynamic_cast<ModelInstance> 0048b150 of front() 0048b970 both throw 00822374;
		// Humanoid::modelIsCharacter 005d9a20 else 00822348; then "fonts\\humanoidSound.rbxm" 0082232c,
		// "fonts\\humanoidHealth.rbxm" 00822310 and "fonts\\humanoidAnimate.rbxm" 008222f4, each loaded into its own
		// vector and std::for_each 0048d370 with boost::bind(&addChild 0048a670, model, _1) 0048cc00. Then
		// model->setName(getName()) through Instance vtable slot 1, `if (inGame) humanoid->buildJoints()` 005d9340,
		// Instance::propArchivable (00973e8c GetSet slot 3) set false, setCharacter 004944b0, model->setParent(workspace),
		// loadCharacterAppearance(!inGame) 00495380, then find<SpawnerService>(this) 00491ea0: when found it calls the
		// SpawnerService spawn routine 005d2b80 (thiscall: shared_ptr<ModelInstance> copy, Player*) and skips the drop;
		// otherwise RootInstance::moveToPoint 005909e0 (model, Vector3(0, 20 [008222f0], 25 [008222ec])).
		// SpawnerService::SpawnPlayer 005d2b80 is now declared (v8datamodel/SpawnerService.h) and called by that name.
		// ContentId::fromAssets(const char*) 0055bd80 is now declared in util/ContentProvider.h and buildJoints 005d9340
		// in humanoid/Humanoid2008.h, which unblocked this body.
		void Player::loadCharacter(bool inGame)
		{
			Workspace* workspace = ServiceProvider::find<Workspace>(this);
			if (!workspace)
				throw std::runtime_error("LoadCharacter can only be called when Player is in the world");

			if (!Players::backendProcessing(this, true))
				throw std::runtime_error("LoadCharacter can only be called by the backend server");

			std::vector<boost::shared_ptr<Instance> > instances;
			ServiceProvider::create<ContentProvider>(this)->load(ContentId::fromAssets("fonts\\character.rbxm"), instances);

			if (instances.size() != 1)
				throw std::runtime_error("character.rbxm should contain a Character model");

			boost::shared_ptr<ModelInstance> model = boost::shared_dynamic_cast<ModelInstance>(instances.front());
			if (!model)
				throw std::runtime_error("character.rbxm should contain a Character model");

			Humanoid* humanoid = Humanoid::modelIsCharacter(model.get());
			if (!humanoid)
				throw std::runtime_error("character.rbxm should contain a humanoid");

			{
				std::vector<boost::shared_ptr<Instance> > extraSound;
				ServiceProvider::create<ContentProvider>(this)->load(ContentId::fromAssets("fonts\\humanoidSound.rbxm"), extraSound);
				std::for_each(extraSound.begin(), extraSound.end(), boost::bind(&addChild, model, _1));
			}
			{
				std::vector<boost::shared_ptr<Instance> > extraHealth;
				ServiceProvider::create<ContentProvider>(this)->load(ContentId::fromAssets("fonts\\humanoidHealth.rbxm"), extraHealth);
				std::for_each(extraHealth.begin(), extraHealth.end(), boost::bind(&addChild, model, _1));
			}
			{
				std::vector<boost::shared_ptr<Instance> > extraAnimate;
				ServiceProvider::create<ContentProvider>(this)->load(ContentId::fromAssets("fonts\\humanoidAnimate.rbxm"), extraAnimate);
				std::for_each(extraAnimate.begin(), extraAnimate.end(), boost::bind(&addChild, model, _1));
			}

			model->setName(getName());
			if (inGame)
				humanoid->buildJoints();
			Instance::propArchivable.setValue(model.get(), false);
			setCharacter(model.get());
			model->setParent(workspace);
			loadCharacterAppearance(!inGame);

			if (SpawnerService* spawnerService = ServiceProvider::find<SpawnerService>(this))
				spawnerService->SpawnPlayer(model, this);   // 005d2b80 (declared in v8datamodel/SpawnerService.h)
			else
				workspace->moveToPoint(model.get(), G3D::Vector3(0.0f, 20.0f, 25.0f));
		}

		// 0048c3e0 (registry placeholder func_0048c3e0; donor Network/Player.cpp body): Players::backendProcessing
		// 00495eb0 (this, true), else std::runtime_error 00409d50 with the literal 008216d0; then, when the character
		// (+0x170) is set, Instance::for_eachChild<void (*)(Instance*)> 0045c470 with setAppearanceParentNull 004899b0.
		void Player::removeCharacterAppearance()
		{
			if (!Players::backendProcessing(this, true))
				throw std::runtime_error("RemoveCharacterAppearance can only be called by the backend server");

			if (character)
				character->for_eachChild(&setAppearanceParentNull);
		}

		// 00495380 loadCharacterAppearance(bool blocking): PARKED (not compiled; 1041 bytes).
		// Evidence: backendProcessing(this, true) else runtime_error 008222a8; removeCharacterAppearance 0048c3e0 (above); `character (+0x170) && !characterAppearance.empty() (+0x1a8)`;
		// an outer vector<string> split on ";" 008212ac (is_any_of 0048e620, split 004952f0). With the argument set:
		// the donor block (its own vector<shared_ptr<Instance>> and an inner re-split vector<string>, per string
		// ContentId(const std::string&) 00615440 + create<ContentProvider>(this) 00465210 ->load 005628e0), then
		// std::for_each 0048d0f0 with boost::bind(&setAppearanceParent 0048a690, character, _1) 0048cc00 and
		// ~vector 005a2fe0. Without it: per outer string an asynchronous ContentProvider request 00562f70 whose
		// boost::function 00493210 binds the file-local callback 00492360 (bind 0048d200) to the character and a
		// shared_from<> 00618a40 of an object built by 004651c0 (this, _1, _2). Remaining
		// blocker: registry identities for 00492360 / 004651c0 / 00562f70 / 00493210 / 0048d200 (all placeholders).
		// Batch 58: the callback 00492360 (onCharacterAppearanceLoaded) and its task 0048d630 (setAppearanceParents) are
		// now written above (inferred names, exact with bind 0048caa0 and function ctor 00491da0); still open for this
		// body: 00562f70 (ContentProvider async request), 004651c0 and the function ctor 00493210 / manager 0048e470.
	}
}
