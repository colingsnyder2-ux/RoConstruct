// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /DNOMINMAX /fp:fast /U_RELEASEASSERT /I{headers}/engine-world /I{headers}/variants/part-embedded
#include "v8datamodel/RootInstance.h"
#include "v8datamodel/PartInstance.h"
#include "tool/Dragger.h"
#include "tool/MegaDragger.h"
#include "tool/DragUtilities.h"
#include "v8datamodel/SpawnLocation.h"
#include "v8datamodel/Camera.h"
#include "v8datamodel/Teams.h"
#include "v8datamodel/Hopper.h"
#include "v8datamodel/Backpack.h"
#include "v8datamodel/Tool.h"
#include "v8datamodel/Lighting2008.h"
#include "v8datamodel/Sky.h"
#include "Network/Players.h"
#include <boost/bind.hpp>
#include "v8datamodel/Decal.h"
#include "v8datamodel/Workspace.h"
#include "v8world/World.h"

namespace RBX
{
	template<class Class>
	Class* ServiceProvider::create(const Instance* context)
	{
		for (const Instance* instance = context; instance; instance = instance->getParent())
		{
			if (const ServiceProvider* provider = dynamic_cast<const ServiceProvider*>(instance))
				return provider->create<Class>();
		}
		return NULL;
	}

	// 00590e20 is called only by insertInstances 005911d0 (now built below as well); the explicit instantiation is kept
	// for the ordering of the earlier proof.
	template Lighting* ServiceProvider::create<Lighting>(const Instance* context);

	RootInstance::~RootInstance() {}

	void RootInstance::onDescendentAdded(Instance* instance)
	{
		ModelInstance::onDescendentAdded(instance);
		ControllersUsed.setDirty();
	}

	void RootInstance::onDescendentRemoving(const boost::shared_ptr<Instance>& instance)
	{
		ControllersUsed.setDirty();
		ModelInstance::onDescendentRemoving(instance);
	}

	void RootInstance::setInsertPoint(const G3D::Vector3& topCenter)
	{
		insertPoint = Dragger::toGrid(topCenter);
	}

	G3D::Vector3 RootInstance::computeIdeInsertPoint() const
	{
		insertPoint.y = G3D::max(0.0f, insertPoint.y);
		float tempY = insertPoint.y;
		G3D::Vector3 newInsertPoint = getExtentsWorld().clip(insertPoint);
		insertPoint = newInsertPoint;
		insertPoint.y = tempY;
		insertPoint = Dragger::toGrid(insertPoint);
		return insertPoint;
	}

	void RootInstance::moveSafe(MegaDragger& megaDragger, G3D::Vector3 move, MoveType moveType)
	{
		megaDragger.startDragging();
		megaDragger.alignAndCleanParts();
		if (moveType == MOVE_DROP)
			megaDragger.safeMoveYDrop(move);
		else
			megaDragger.safeMoveNoDrop(move);
		megaDragger.finishDragging();
	}

	void RootInstance::moveSafe(
	    std::vector<boost::weak_ptr<PartInstance> >& partArray, G3D::Vector3 move, MoveType moveType)
	{
		MegaDragger megaDragger(NULL, partArray, this);
		moveSafe(megaDragger, move, moveType);
	}

	void RootInstance::moveToIdeInsertPoint(std::vector<boost::weak_ptr<PartInstance> >& partArray)
	{
		if (partArray.size() > 0)
		{
			Extents extents = DragUtilities::computeExtents(partArray);
			G3D::Vector3 insertPoint = computeIdeInsertPoint();
			G3D::Vector3 moveToInsert = Dragger::toGrid(insertPoint - extents.bottomCenter());
			moveSafe(partArray, moveToInsert, MOVE_DROP);
		}
	}

	void RootInstance::insertToTree(
	    const std::vector<boost::shared_ptr<Instance> >& instances, Instance* requestedParent)
	{
		std::vector<boost::weak_ptr<PartInstance> > partArray;
		insertRaw(instances, requestedParent, partArray);
		if (!partArray.empty())
			moveSafe(partArray, G3D::Vector3::zero(), MOVE_NO_DROP);
	}

	G3D::Vector3 RootInstance::computeCharacterInsertPoint(const Extents& extents) const
	{
		ModelInstance* character = Network::Players::findLocalCharacter(this);
		if (character)
		{
			G3D::Vector3 cameraLook = getGCamera().getCoordinateFrame().lookVector();
			float lookY = cameraLook.y;
			cameraLook.y = 0.0f;
			cameraLook.unitize();

			G3D::Vector3 halfSize = extents.size() * 0.5f;
			float halfY = halfSize.y;
			halfSize.y = 0.0f;

			std::vector<boost::weak_ptr<PartInstance> > partArray;
			PartInstance::findParts(character, partArray);

			Extents modelExtents = DragUtilities::computeExtents(partArray);

			G3D::Vector3 insertPoint =
			    modelExtents.bottomCenter() + cameraLook * 7.0f +
			    G3D::Vector3(halfSize.x * cameraLook.x, halfSize.y * cameraLook.y, cameraLook.z * halfSize.z);
			insertPoint = Dragger::toGrid(insertPoint);

			return insertPoint;
		}
		else
		{
			RBXASSERT(0);
			return computeIdeInsertPoint();
		}
	}

	void RootInstance::moveToPoint(PVInstance* pv, G3D::Vector3 point)
	{
		if (this->contains(pv))
		{
			RBXASSERT(pv->getPrimaryPart());

			std::vector<PVInstance*> pvInstances;
			pvInstances.push_back(pv);

			G3D::Vector3 move = Dragger::toGrid(point - pv->getLocation().translation);

			MegaDragger megaDragger(pv->getPrimaryPart(), pvInstances, this);
			moveSafe(megaDragger, move, MOVE_NO_DROP);
		}
	}

	void RootInstance::moveToCharacterInsertPoint(std::vector<boost::weak_ptr<PartInstance> >& partArray)
	{
		if (partArray.size() > 0)
		{
			Extents extents = DragUtilities::computeExtents(partArray);

			G3D::Vector3 characterInsertPoint = computeCharacterInsertPoint(extents);
			G3D::Vector3 moveToInsert = Dragger::toGrid(characterInsertPoint - extents.bottomCenter());

			moveSafe(partArray, moveToInsert, MOVE_DROP);
		}
	}

	void RootInstance::insertRaw(const std::vector<boost::shared_ptr<Instance> >& instances, Instance* requestedParent,
	    std::vector<boost::weak_ptr<PartInstance> >& partArray)
	{
		RBXASSERT(requestedParent && this->contains(requestedParent));

		std::for_each(instances.begin(), instances.end(), boost::bind(&Instance::setParent, _1, requestedParent));

		for (size_t i = 0; i < instances.size(); ++i)
			PartInstance::findParts(instances[i].get(), partArray);

		DragUtilities::join(partArray);
	}

	void RootInstance::insertCharacterView(const std::vector<boost::shared_ptr<Instance> >& instances,
	    std::vector<boost::weak_ptr<PartInstance> >& partArray)
	{
		RBXASSERT(instances.size() > 0);

		if (instances.size() == 1)
		{
			Instance* instance = instances[0].get();
			if (dynamic_cast<HopperBin*>(instance))
			{
				Network::Player* localPlayer = Network::Players::findLocalPlayer(this);
				if (localPlayer)
				{
					instance->setParent(localPlayer->getPlayerBackpack());
					return;
				}
			}
		}

		insertRaw(instances, this, partArray);
		moveToCharacterInsertPoint(partArray);
	}

	void RootInstance::insertIdeView(const std::vector<boost::shared_ptr<Instance> >& instances,
	    std::vector<boost::weak_ptr<PartInstance> >& partArray, PromptMode promptMode)
	{
		RBXASSERT(instances.size() > 0);

		if (instances.size() == 1)
		{
			Instance* instance = instances[0].get();
			if (dynamic_cast<HopperBin*>(instance))
			{
				instance->setParent(ServiceProvider::create<StarterPackService>(this));
				return;
			}
			else if (dynamic_cast<Tool*>(instance))
			{
				if (promptMode == ALLOW_PROMPTS &&
				    MessageBoxA(NULL, "Put this tool into the starter pack (otherwise drop into the 3d view)?",
				        "Inserting Tool", MB_YESNO) == IDYES)
				{
					instance->setParent(ServiceProvider::create<StarterPackService>(this));
					return;
				}
			}
		}

		insertRaw(instances, this, partArray);
		if (!partArray.empty())
		{
			moveToIdeInsertPoint(partArray);
			Extents extents = DragUtilities::computeExtents(partArray);
			getCamera()->lookAt(extents.center());
		}
	}

	void RootInstance::insert3dView(const std::vector<boost::shared_ptr<Instance> >& instances, PromptMode promptMode)
	{
		RBXASSERT(instances.size() > 0);

		std::vector<boost::weak_ptr<PartInstance> > partArray;
		if (Network::Players::findLocalCharacter(this))
			insertCharacterView(instances, partArray);
		else
			insertIdeView(instances, partArray, promptMode);

		if (partArray.size() > 0)
		{
			Extents extents = DragUtilities::computeExtents(partArray);
			getCamera()->zoomExtents(extents, viewPort, Camera::ZOOM_OUT_ONLY);
		}
	}

	void RootInstance::insertSpawnLocation(SpawnLocation* s)
	{
		if (!s->neutral)
		{
			Teams* teams = ServiceProvider::create<Teams>(this);
			if (!teams->teamExists(s->getTeamColor()))
			{
				boost::shared_ptr<Team> team = Creatable<Instance>::create<Team>();
				team->setParent(teams);
				team->setTeamColor(s->getTeamColor());
				team->setName(s->getTeamColor().name() + " Team");
			}
		}
	}
}

// 005911d0 RootInstance::insertInstances (825 bytes, ret 0x10). The Decal branch calls the Workspace member
// 005a3d40 (thiscall, Decal*; Selection::setSelection 00567770 on the decal, then setMouseCommand 005a1fc0 with a new
// 0x50-byte DecalTool 005a19f0(workspace, decal)), declared in v8datamodel/Workspace.h as
// startDecalDrag(Decal*) (INFERRED name, later Roblox Workspace::startDecalDrag; body in WorkspaceUpdate.cpp).
namespace RBX
{
	void recordCameraHistory(const char* name, const Instance* context); // 0058c5c0 (CSelectionTreeCtrl.cpp pattern)

	void RootInstance::insertInstances(const std::vector<boost::shared_ptr<Instance> >& instances,
	    Instance* requestedParent, InsertMode insertMode, PromptMode promptMode)
	{
		if (requestedParent && !this->contains(requestedParent))
		{
			std::for_each(instances.begin(), instances.end(), boost::bind(&Instance::setParent, _1, requestedParent));
			return;
		}

		std::vector<boost::shared_ptr<Instance> > remaining;
		for (size_t i = 0; i < instances.size(); ++i)
		{
			Instance* instance = instances[i].get();
			if (Sky* sky = dynamic_cast<Sky*>(instance))
			{
				Lighting* lighting = ServiceProvider::create<Lighting>(this);
				lighting->replaceSky(sky);
			}
			else if (dynamic_cast<Team*>(instance))
			{
				instance->setParent(ServiceProvider::create<Teams>(this));
			}
			else if (HopperBin* hopperBin = dynamic_cast<HopperBin*>(instance))
			{
				if (Network::Player* player = Network::Players::findLocalPlayer(this))
					hopperBin->setParent(player->getPlayerBackpack());
				else
					hopperBin->setParent(ServiceProvider::create<StarterPackService>(this));
			}
			else if (SpawnLocation* spawnLocation = dynamic_cast<SpawnLocation*>(instance))
			{
				insertSpawnLocation(spawnLocation);
				remaining.push_back(instances[i]);
			}
			else if (Decal* decal = dynamic_cast<Decal*>(instance))
			{
				if (insertMode == INSERT_TO_3D_VIEW)
				{
					if (Workspace* workspace = ServiceProvider::find<Workspace>(this)) // 00491e50
						workspace->startDecalDrag(decal);                              // 005a3d40
					return;
				}
			}
			else
			{
				remaining.push_back(instances[i]);
			}
		}

		if (!remaining.empty())
		{
			if (!requestedParent)
				requestedParent = this;

			switch (insertMode)
			{
			case INSERT_RAW: {
				std::vector<boost::weak_ptr<PartInstance> > partArray;
				insertRaw(remaining, requestedParent, partArray);
			}
			break;
			case INSERT_TO_TREE:
				insertToTree(remaining, requestedParent);
				break;
			case INSERT_TO_3D_VIEW:
				insert3dView(remaining, promptMode);
				break;
			}
			recordCameraHistory("Insert", this);
		}
	}

	ControllerTypeArray RootInstance::computeControllersUsed() const
	{
		ControllerTypeArray array;
		for (size_t i = 0; i < numChildren(); ++i)
		{
			const PVInstance* pvChild = dynamic_cast<const PVInstance*>(getChild(i));
			if (pvChild)
			{
				if (pvChild->isControllable())
					array.setController(pvChild->getControllerType(), true);
			}
		}
		return array;
	}

#pragma warning(push)
#pragma warning(disable : 4355)

	// 00591580
	RootInstance::RootInstance()
	    : ControllersUsed(this, &RootInstance::computeControllersUsed),
	      insertPoint(G3D::Vector3::zero()),
	      viewPort(G3D::Vector2(800.0f, 600.0f)),
	      world(new World())
	{
	}

#pragma warning(pop)
}

template class boost::_bi::list1<boost::shared_ptr<RBX::Instance> const&>;
template class boost::_bi::value<RBX::Instance*>;
template class boost::mpl::bool_<1>;
template class boost::shared_ptr<RBX::Team>;
template class std::_Container_base_aux_alloc_real<std::allocator<boost::weak_ptr<RBX::PartInstance> > >;
template class std::allocator<RBX::Reflection::ClassDescriptor*>;
template class std::allocator<RBX::Reflection::FunctionDescriptor*>;
template class std::allocator<RBX::Reflection::MemberDescriptorContainer<RBX::Reflection::FunctionDescriptor>*>;
template class std::allocator<RBX::Reflection::MemberDescriptorContainer<RBX::Reflection::PropertyDescriptor>*>;
template class std::allocator<RBX::Reflection::MemberDescriptorContainer<RBX::Reflection::SignalDescriptor>*>;
template class std::allocator<RBX::Reflection::PropertyDescriptor*>;
template class std::allocator<RBX::Reflection::SignalDescriptor*>;
template class std::allocator<std::_Aux_cont>;
template class std::auto_ptr<RBX::World>;
template class std::vector<bool, std::allocator<bool> >;
template class std::vector<boost::weak_ptr<RBX::PartInstance>, std::allocator<boost::weak_ptr<RBX::PartInstance> > >;
