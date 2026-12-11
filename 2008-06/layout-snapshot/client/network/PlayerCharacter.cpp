// =============================================================================
// Player__PlayerCharacter.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/network/Player__PlayerCharacter.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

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
#include <boost/bind.hpp>
#include <algorithm>
#include <stdexcept>

void addChild(const boost::shared_ptr<RBX::ModelInstance>& parent, const boost::shared_ptr<RBX::Instance>& child);
void setAppearanceParentNull(RBX::Instance* instance);
void setAppearanceParent(boost::shared_ptr<RBX::Instance> parent, boost::shared_ptr<RBX::Instance> instance);

typedef boost::_bi::bind_t<void, void (*)(boost::shared_ptr<RBX::Instance>, boost::shared_ptr<RBX::Instance>),
	boost::_bi::list2<boost::_bi::value<boost::shared_ptr<RBX::ModelInstance> >, boost::arg<1> > > SetAppearanceParentBinder;
template SetAppearanceParentBinder std::for_each(std::vector<boost::shared_ptr<RBX::Instance> >::iterator,
	std::vector<boost::shared_ptr<RBX::Instance> >::iterator, SetAppearanceParentBinder);

namespace RBX
{
	namespace Network
	{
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

		void Player::removeCharacterAppearance()
		{
			if (!Players::backendProcessing(this, true))
				throw std::runtime_error("RemoveCharacterAppearance can only be called by the backend server");

			if (character)
				character->for_eachChild(&setAppearanceParentNull);
		}

	}
}
