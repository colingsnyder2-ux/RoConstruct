// RootInstance.cpp
// RootInstance container, camera/edit verbs, and Fill/Dropper/ModelSetPrimaryPart tools.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/DebrisService.h"
#include "v8datamodel/TimerService.h"
#include "v8tree/ServiceFind.h"
#include "humanoid/Humanoid.h"
#include "v8datamodel/SpawnLocation.h"
#include "v8datamodel/GeometryService.h"
#include "v8datamodel/Workspace.h"
#include "v8world/ContactManager.h"
#include "v8datamodel/Filters.h"
#include "v8datamodel/PhysicsService.h"
#include "util/Log.h"
#include "GlobalSettingsValues.h"
#include "v8datamodel/ForceField.h"
#include "AppDraw/Draw.h"
#include "v8datamodel/Message.h"
#include "Network/Players.h"
#include "gui/GuiBuilder.h"
#include <boost/algorithm/string/trim.hpp>
#include "v8datamodel/Flag.h"
#include "v8datamodel/FlagStand.h"
#include "v8datamodel/FlagStandService.h"
#include "v8datamodel/Sparkles.h"
#include "tool/Dragger.h"
#include "tool/MegaDragger.h"
#include "tool/DragUtilities.h"
#include "v8datamodel/Teams.h"
#include "v8datamodel/Backpack.h"
#include "v8datamodel/Lighting.h"
#include "v8datamodel/Sky.h"
#include "v8datamodel/Decal.h"
#include "StandardVerbs.h"
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Selection.h"
#include "util/Sound.h"
#include "CameraCommands.h"
#include "v8xml/SerializerV2.h"
#include "v8datamodel/Feature.h"
#include "v8datamodel/ToolsPart.h"
#include "v8datamodel/Rocket.h"
#include "v8kernel/Kernel.h"
#include "v8datamodel/JointsService.h"
#include "v8tree/InstanceAncestry.h"


namespace RBX
{
	char sRootInstance[] = "RootInstance";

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

	// Picks an insert point for studio inserts, clipped to the world extents and snapped to grid.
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

	// Drags parts by an offset, either dropping them downward or without dropping.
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

	// Moves parts to the studio insert point, dropping them onto whatever is below.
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

	// Parents instances under a chosen object and nudges their parts clear of overlaps.
	void RootInstance::insertToTree(
	    const std::vector<boost::shared_ptr<Instance> >& instances, Instance* requestedParent)
	{
		std::vector<boost::weak_ptr<PartInstance> > partArray;
		insertRaw(instances, requestedParent, partArray);
		if (!partArray.empty())
			moveSafe(partArray, G3D::Vector3::zero(), MOVE_NO_DROP);
	}

	// Picks an insert point just in front of the local character, based on camera direction.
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

			G3D::Vector3 insertPoint = modelExtents.bottomCenter() + cameraLook * 7.0f +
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

	// Drags a model or part so its location lands on a grid-snapped point.
	void RootInstance::moveToPoint(PVInstance* pv, G3D::Vector3 point)
	{
		if (contains(pv))
		{
			RBXASSERT(pv->getPrimaryPart());

			std::vector<PVInstance*> pvInstances;
			pvInstances.push_back(pv);

			G3D::Vector3 move = Dragger::toGrid(point - pv->getLocation().translation);

			MegaDragger megaDragger(pv->getPrimaryPart(), pvInstances, this);
			moveSafe(megaDragger, move, MOVE_NO_DROP);
		}
	}

	// Moves parts to the insert point in front of the local character.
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

	// Parents instances, collects their parts and joins them.
	void RootInstance::insertRaw(const std::vector<boost::shared_ptr<Instance> >& instances, Instance* requestedParent,
	    std::vector<boost::weak_ptr<PartInstance> >& partArray)
	{
		RBXASSERT(requestedParent && contains(requestedParent));

		std::for_each(instances.begin(), instances.end(), boost::bind(&Instance::setParent, _1, requestedParent));

		for (size_t i = 0; i < instances.size(); ++i)
			PartInstance::findParts(instances[i].get(), partArray);

		DragUtilities::join(partArray);
	}

	// Inserts during play, sending a single hopper tool to the backpack instead of the world.
	void RootInstance::insertCharacterView(const std::vector<boost::shared_ptr<Instance> >& instances,
	    std::vector<boost::weak_ptr<PartInstance> >& partArray)
	{
		RBXASSERT(!instances.empty());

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

	// Inserts in studio, offering the starter pack for tools, then moves parts and the camera.
	void RootInstance::insertIdeView(const std::vector<boost::shared_ptr<Instance> >& instances,
	    std::vector<boost::weak_ptr<PartInstance> >& partArray, PromptMode promptMode)
	{
		RBXASSERT(!instances.empty());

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

	// Inserts into the 3D view using the character or studio placement rules, then joins parts.
	void RootInstance::insert3dView(const std::vector<boost::shared_ptr<Instance> >& instances, PromptMode promptMode)
	{
		RBXASSERT(!instances.empty());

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

	// Creates the matching team for a non-neutral spawn location if it is missing.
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

	// RootInstance::insertInstances.

	// Sorts inserted objects by type and routes each to the right parent and placement.
	void RootInstance::insertInstances(const std::vector<boost::shared_ptr<Instance> >& instances,
	    Instance* requestedParent, InsertMode insertMode, PromptMode promptMode)
	{
		if (requestedParent && !contains(requestedParent))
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
					if (Workspace* workspace = ServiceProvider::find<Workspace>(this))
						workspace->startDecalDrag(decal);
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
				case INSERT_RAW:
				{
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

	// Collects which controller types the child models use.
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

	RootInstance::RootInstance()
	    : ControllersUsed(this, &RootInstance::computeControllersUsed),
	      insertPoint(G3D::Vector3::zero()),
	      viewPort(G3D::Vector2(800.0f, 600.0f)),
	      world(new World())
	{
	}

	inline const G3D::Rect2D& RootInstance::getViewPort()
	{
		return viewPort;
	}

	void CameraVerb::doIt(IDataState* state)
	{
		ServiceProvider::create<Soundscape::SoundService>(static_cast<Instance*>(workspace))->playSound(STEP_SOUND);
		state->setDirty(true);
	}

	CameraVerb::CameraVerb(std::string name, Workspace* ws) : Verb(ws, name), workspace(ws), selection(ws) {}

	void CameraPanLeftCommand::doIt(IDataState* state)
	{
		workspace->getCamera()->panUnits(-1);
		CameraVerb::doIt(state);
	}

	void CameraPanRightCommand::doIt(IDataState* state)
	{
		workspace->getCamera()->panUnits(1);
		CameraVerb::doIt(state);
	}

	// Tilts the camera up one step.
	void CameraTiltUpCommand::doIt(IDataState* state)
	{
		Camera* camera = workspace->getCamera();
		if (camera->tiltUnits(-1))
			CameraVerb::doIt(state);
	}

	bool CameraTiltUpCommand::isEnabled() const
	{
		Camera* camera = workspace->getCamera();
		return camera->canTilt(-1);
	}

	// Tilts the camera down one step.
	void CameraTiltDownCommand::doIt(IDataState* state)
	{
		Camera* camera = workspace->getCamera();
		if (camera->tiltUnits(1))
			CameraVerb::doIt(state);
	}

	bool CameraTiltDownCommand::isEnabled() const
	{
		Camera* camera = workspace->getCamera();
		return camera->canTilt(1);
	}

	// Zooms the camera in.
	void CameraZoomInCommand::doIt(IDataState* state)
	{
		Camera* camera = workspace->getCamera();
		if (camera->zoom(1.0f))
			CameraVerb::doIt(state);
	}

	bool CameraZoomInCommand::isEnabled() const
	{
		Camera* camera = workspace->getCamera();
		return camera->canZoom(1);
	}

	// Zooms the camera out.
	void CameraZoomOutCommand::doIt(IDataState* state)
	{
		Camera* camera = workspace->getCamera();
		if (camera->zoom(-1.0f))
			CameraVerb::doIt(state);
	}

	bool CameraZoomOutCommand::isEnabled() const
	{
		Camera* camera = workspace->getCamera();
		return camera->canZoom(-1);
	}

	void CameraModelViewCommand::doIt(IDataState* state)
	{
		workspace->setImageServerView(workspace->getViewPort());
		CameraVerb::doIt(state);
	}

	// Enabled when something is selected and the camera is in fixed mode.
	bool CameraCenterCommand::isEnabled() const
	{
		bool hasSelection = ServiceClient<FilteredSelection<PVInstance> >(workspace)->size() >= 1;
		if (hasSelection)
		{
			Camera* camera = workspace->getCamera();
			if (camera && camera->getCameraType() == Camera::FIXED_CAMERA)
				return true;
		}
		return false;
	}

	template <>
	boost::shared_ptr<Workspace> shared_from<Workspace>(Workspace*);

	EditSelectionVerb::EditSelectionVerb(VerbContainer* container, std::string name, DataModel* dm)
	    : Verb(container, name),
	      workspace(shared_from(dm ? dm->create<Workspace>() : NULL)),
	      selection(dm),
	      dataModel(dm)
	{
	}

	DeleteBase::DeleteBase(VerbContainer* container, DataModel* dm, std::string name)
	    : EditSelectionVerb(container, name, dm), rewardHopper(false)
	{
	}

	// Toggles both statistics overlays.
	void StatsCommand::doIt(IDataState*)
	{
		GuiRoot* root = dataModel->getGuiRoot();
		TopMenuBar* first = dynamic_cast<TopMenuBar*>(root->findFirstChildByName("StatsHud1"));
		if (first)
			first->setVisible(!first->isVisible());
		TopMenuBar* second = dynamic_cast<TopMenuBar*>(root->findFirstChildByName("StatsHud2"));
		if (second)
			second->setVisible(!second->isVisible());
	}

	bool StatsCommand::isEnabled() const
	{
		GuiRoot* root = dataModel->getGuiRoot();
		return dynamic_cast<TopMenuBar*>(root->findFirstChildByName("StatsHud1")) != 0;
	}

	// Checked while the statistics overlay is visible.
	bool StatsCommand::isChecked() const
	{
		GuiRoot* root = dataModel->getGuiRoot();
		const TopMenuBar* menu = dynamic_cast<TopMenuBar*>(root->findFirstChildByName("StatsHud1"));
		return menu && menu->isVisible();
	}
}

RBX::RunStateVerb::~RunStateVerb() {}

RBX::EditSelectionVerb::~EditSelectionVerb() {}

namespace RBX
{
	RotateAxisCommand::RotateAxisCommand(std::string name, DataModel* model) : EditSelectionVerb(name, model) {}

	ControllerCommand::ControllerCommand(std::string name, DataModel* model) : EditSelectionVerb(name, model) {}

	RotateSelectionVerb::RotateSelectionVerb(DataModel* model) : RotateAxisCommand("SelectionRotate", model) {}

	TiltSelectionVerb::TiltSelectionVerb(DataModel* model) : RotateAxisCommand("SelectionTilt", model) {}

	PrimaryControllerCommand::PrimaryControllerCommand(DataModel* model) : ControllerCommand("Controller1", model) {}

	SecondaryControllerCommand::SecondaryControllerCommand(DataModel* model) : ControllerCommand("Controller2", model)
	{
	}

	G3D::Matrix3 RotateSelectionVerb::getRotationAxis()
	{
		return Math::matrixRotateY();
	}

	FirstPersonCommand::FirstPersonCommand(DataModel* model) : Verb(model, "FirstPersonIndicator"), dataModel(model) {}

	StatsCommand::StatsCommand(DataModel* model) : Verb(model, "Stats"), dataModel(model) {}

	EngineStatsCommand::EngineStatsCommand(DataModel* model) : Verb(model, "EngineStats"), dataModel(model) {}

	JoinCommand::JoinCommand(DataModel* model) : Verb(model, "JoinCommand"), dataModel(model) {}

	ClearStarterpack::ClearStarterpack(DataModel* dm) : Verb(dm, std::string("ClearStarterpack")), dataModel(dm) {}

	ClearBackpack::ClearBackpack(DataModel* dm)
	    : Verb(dm ? static_cast<VerbContainer*>(dm) : 0, std::string("ClearBackpack")),
	      dataModel(dm)
	{
	}

	ForceAssertionCommand::ForceAssertionCommand(DataModel* model) : Verb(model, "ForceAssertion") {}

	DeleteBase::DeleteBase(DataModel* model, std::string name, bool reward)
	    : EditSelectionVerb(name, model), rewardHopper(reward)
	{
	}

	inline MoveUpSelectionVerb::MoveUpSelectionVerb(DataModel* dm, const std::string& name, float height)
	    : EditSelectionVerb(name, dm), moveUpHeight(height)
	{
	}

	MoveUpPlateVerb::MoveUpPlateVerb(DataModel* dm) : MoveUpSelectionVerb(dm, "SelectionUpPlate", 0.4f) {}

	MoveUpBrickVerb::MoveUpBrickVerb(DataModel* dm) : MoveUpSelectionVerb(dm, "SelectionUpBrick", 1.2f) {}

	static bool controllable(PVInstance* item)
	{
		return item->isControllable();
	}

	// Enabled when the selection holds something controllable.
	bool ControllerCommand::isEnabled() const
	{
		if (!(selection->size() > 0))
			return false;
		FilteredSelection<PVInstance>* items =
		    ServiceProvider::create<FilteredSelection<PVInstance> >(static_cast<const ServiceProvider*>(dataModel));
		return items->findFirst(controllable) != NULL;
	}
}

// Appends the object's XML node to the tree.
void __cdecl collectSelection(XmlElement* root, boost::shared_ptr<RBX::Instance> instance)
{
	if (XmlElement* node = instance->write())
		root->addChild(node);
}

namespace RBX
{
// Throws when a network client that is not the server tries an edit command.
	boost::shared_ptr<ModelInstance> Workspace::group(std::vector<boost::shared_ptr<Instance> >::const_iterator first,
	    std::vector<boost::shared_ptr<Instance> >::const_iterator last)
	{
		boost::shared_ptr<ModelInstance> result = Creatable<Instance>::create<ModelInstance>();
		result->setParent(this);
		for (; first != last; ++first)
			(*first)->setParent(result.get());
		return result;
	}

	boost::shared_ptr<Instance> Selection::back() const
	{
		return selection->size() > 0 ? selection->back() : boost::shared_ptr<Instance>();
	}

	static void checkRunPermissions(Instance* instance)
	{
		if (Network::Players::clientIsPresent(instance, true) && !Network::Players::serverIsPresent(instance, true))
		{
			std::string message("Insufficinet permissions");
			throw std::runtime_error(message);
		}
	}

	// Copies the selection by serializing it and inserting the copy.
	void DuplicateSelectionVerb::doIt(IDataState* state)
	{
		checkRunPermissions(dataModel);
		std::auto_ptr<XmlElement> root(SerializerV2::newRootElement());
		ServiceProvider::create<Selection>(static_cast<const ServiceProvider*>(dataModel));
		std::for_each(
		    selection->selection->begin(), selection->selection->end(), boost::bind(collectSelection, root.get(), _1));
		SerializerV2::isolateHandles(root.get());
		std::vector<boost::shared_ptr<Instance> > instances;
		workspace->insertItems(root.get(), instances, INSERT_TO_3D_VIEW, ALLOW_PROMPTS);
		selection->setSelection(instances.begin(), instances.end());
		ServiceProvider::create<Soundscape::SoundService>(static_cast<const ServiceProvider*>(dataModel))
		    ->playSound(PING_SOUND);
		recordCameraHistory(getName().c_str(), dataModel);
		state->setDirty(true);
	}

	template <>
	boost::shared_ptr<Workspace> shared_from<Workspace>(Workspace*);

	EditSelectionVerb::EditSelectionVerb(std::string name, DataModel* model)
	    : Verb(model, name), workspace(shared_from(model->getWorkspace())), selection(model), dataModel(model)
	{
	}

	// Enabled when exactly two selected items can be joined by a motor.
	bool JoinCommand::isEnabled() const
	{
		Selection* selection = ServiceProvider::create<Selection>(static_cast<const ServiceProvider*>(dataModel));
		if (selection->size() == 2)
		{
			boost::shared_ptr<Instance> first = selection->front();
			boost::shared_ptr<Instance> last = selection->back();
			if (MotorFeature::canJoin(first.get(), last.get()))
				return true;
		}
		return false;
	}

	// Joins the two selected items with a motor feature.
	void JoinCommand::doIt(IDataState*)
	{
		checkRunPermissions(dataModel);
		Selection* selection = ServiceProvider::create<Selection>(static_cast<const ServiceProvider*>(dataModel));
		if (selection->size() == 2)
		{
			boost::shared_ptr<Instance> first = selection->front();
			boost::shared_ptr<Instance> last = selection->back();
			MotorFeature::join(first.get(), last.get());
		}
	}

	void SelectAllCommand::doIt(IDataState*)
	{
		checkRunPermissions(dataModel);
		dataModel->getWorkspace()->selectAll();
	}

	// Unlocks everything in the workspace.
	void AllCanSelectCommand::doIt(IDataState* state)
	{
		checkRunPermissions(dataModel);
		Workspace* workspace = dataModel->getWorkspace();
		PartInstance::setLocked(workspace, false);
		recordCameraHistory(getName().c_str(), workspace);
		state->setDirty(true);
	}

	bool RunCommand::isEnabled() const
	{
		RunState state = runService->getRunState();
		return !Network::Players::clientIsPresent(dataModel, true) && state != RS_RUNNING;
	}

	bool ResetCommand::isEnabled() const
	{
		RunState state = runService->getRunState();
		return (state == RS_RUNNING || state == RS_PAUSED) && !Network::Players::findLocalPlayer(dataModel);
	}

	bool StopCommand::isEnabled() const
	{
		return runService->getRunState() == RS_RUNNING;
	}

	bool FirstPersonCommand::isEnabled() const
	{
		return dataModel->getWorkspace()->getCamera()->isFirstPersonCamera();
	}

	// Starts the simulation.
	void RunCommand::doIt(IDataState*)
	{
		checkRunPermissions(dataModel);
		RunService* service = runService.operator->();
		service->setRunState(RS_RUNNING);
	}

	// Pauses the simulation.
	void StopCommand::doIt(IDataState*)
	{
		checkRunPermissions(dataModel);
		RunService* service = runService.operator->();
		service->setRunState(RS_PAUSED);
	}

	// Resets the simulation to its normal state.
	void ResetCommand::doIt(IDataState*)
	{
		checkRunPermissions(dataModel);
		RunService* service = runService.operator->();
		service->setRunState(RS_NORMAL);
	}

	RunStateVerb::RunStateVerb(std::string name, DataModel* model)
	    : Verb(model, name), dataModel(model), runService(model)
	{
	}

	BoolPropertyVerb::BoolPropertyVerb(const std::string& name, DataModel* model, const char* property)
	    : EditSelectionVerb(name, model), propertyName(Name::declare(property, -1))
	{
	}

	AnchorVerb::AnchorVerb(DataModel* model) : BoolPropertyVerb("AnchorVerb", model, "Anchored") {}

	TranslucentVerb::TranslucentVerb(DataModel* model) : BoolPropertyVerb("TranslucentVerb", model, "Transparent") {}

	CanCollideVerb::CanCollideVerb(DataModel* model) : BoolPropertyVerb("CanCollideVerb", model, "CanCollide") {}

	GroupSelectionVerb::GroupSelectionVerb(DataModel* model) : EditSelectionVerb("Group", model) {}

	WeldSelectionVerb::WeldSelectionVerb(DataModel* model) : EditSelectionVerb("WeldSelection", model) {}

	SnapSelectionVerb::SnapSelectionVerb(DataModel* model) : EditSelectionVerb("SnapSelection", model) {}

	UngroupSelectionVerb::UngroupSelectionVerb(DataModel* model) : EditSelectionVerb("UnGroup", model) {}

	DuplicateSelectionVerb::DuplicateSelectionVerb(DataModel* model) : EditSelectionVerb("Duplicate", model) {}

	AttachCameraCommand::AttachCameraCommand(DataModel* model) : EditSelectionVerb("AttachCamera", model) {}

	TrackCameraCommand::TrackCameraCommand(DataModel* model) : EditSelectionVerb("TrackCamera", model) {}

	FollowCameraCommand::FollowCameraCommand(DataModel* model) : EditSelectionVerb("FollowCamera", model) {}

	WatchCameraCommand::WatchCameraCommand(DataModel* model) : EditSelectionVerb("WatchCamera", model) {}

	MoveDownSelectionVerb::MoveDownSelectionVerb(DataModel* model) : EditSelectionVerb("SelectionDown", model) {}

	// Attaches the camera to the selected object.
	void AttachCameraCommand::doIt(IDataState* state)
	{
		PVInstance* subject =
		    ServiceProvider::create<FilteredSelection<PVInstance> >(static_cast<const ServiceProvider*>(dataModel))
		        ->front();
		workspace->getCamera()->setCameraType(Camera::ATTACH_CAMERA);
		workspace->getCamera()->setCameraSubject(subject);
		recordCameraHistory(getName().c_str(), workspace.get());
		state->setDirty(true);
	}

	// Makes the camera watch the selected object.
	void WatchCameraCommand::doIt(IDataState* state)
	{
		PVInstance* subject =
		    ServiceProvider::create<FilteredSelection<PVInstance> >(static_cast<const ServiceProvider*>(dataModel))
		        ->front();
		workspace->getCamera()->setCameraType(Camera::WATCH_CAMERA);
		workspace->getCamera()->setCameraSubject(subject);
		recordCameraHistory(getName().c_str(), workspace.get());
		state->setDirty(true);
	}

	// Makes the camera track the selected object.
	void TrackCameraCommand::doIt(IDataState* state)
	{
		PVInstance* subject = dynamic_cast<PVInstance*>(
		    ServiceProvider::create<Selection>(static_cast<const ServiceProvider*>(dataModel))->front().get());
		if (subject)
		{
			workspace->getCamera()->setCameraSubject(subject);
			workspace->getCamera()->setCameraType(Camera::TRACK_CAMERA);
		}
		recordCameraHistory(getName().c_str(), workspace.get());
		state->setDirty(true);
	}

	// Makes the camera follow the selected object.
	void FollowCameraCommand::doIt(IDataState* state)
	{
		PVInstance* subject =
		    ServiceProvider::create<FilteredSelection<PVInstance> >(static_cast<const ServiceProvider*>(dataModel))
		        ->front();
		workspace->getCamera()->setCameraType(Camera::FOLLOW_CAMERA);
		workspace->getCamera()->setCameraSubject(subject);
		recordCameraHistory(getName().c_str(), workspace.get());
		state->setDirty(true);
	}

	// Enabled when anything is selected.
	bool WeldSelectionVerb::isEnabled() const
	{
		if (!(selection->size() > 0))
			return false;
		Selection* selected = ServiceProvider::create<Selection>(static_cast<const ServiceProvider*>(dataModel));
		return selected->size() > 0;
	}

	// Enabled when anything is selected.
	bool SnapSelectionVerb::isEnabled() const
	{
		if (!(selection->size() > 0))
			return false;
		Selection* selected = ServiceProvider::create<Selection>(static_cast<const ServiceProvider*>(dataModel));
		return selected->size() > 0;
	}

	bool DuplicateSelectionVerb::isEnabled() const
	{
		Selection* selected = ServiceProvider::create<Selection>(static_cast<const ServiceProvider*>(dataModel));
		return selected->size() > 0;
	}

	// Enabled when two or more items are selected.
	bool GroupSelectionVerb::isEnabled() const
	{
		if (!(selection->size() > 0))
			return false;
		bool ok;
		ServiceClient<Selection> temporary(dataModel);
		ok = temporary->size() > 1;
		return ok;
	}

	static bool hasChildren(ModelInstance* model)
	{
		return model->numChildren() > 0;
	}

	// Enabled when the selection includes a model with children.
	bool UngroupSelectionVerb::isEnabled() const
	{
		if (!(selection->size() > 0))
			return false;
		FilteredSelection<ModelInstance>* selected =
		    ServiceProvider::create<FilteredSelection<ModelInstance> >(static_cast<const ServiceProvider*>(dataModel));
		return selected->findFirst(hasChildren) != 0;
	}

	// Enabled when exactly one object is selected.
	bool AttachCameraCommand::isEnabled() const
	{
		if (!(selection->size() > 0))
			return false;
		bool ok;
		{
			ServiceClient<FilteredSelection<PVInstance> > temporary(dataModel);
			ok = temporary->size() == 1;
		}
		if (ok)
			return true;
		return false;
	}

	// Enabled when exactly one item is selected.
	bool TrackCameraCommand::isEnabled() const
	{
		if (!(selection->size() > 0))
			return false;
		Selection* selected = ServiceProvider::create<Selection>(static_cast<const ServiceProvider*>(dataModel));
		return selected->size() == 1;
	}

	// Enabled when exactly one object is selected.
	bool FollowCameraCommand::isEnabled() const
	{
		if (!(selection->size() > 0))
			return false;
		FilteredSelection<PVInstance>* selected =
		    ServiceProvider::create<FilteredSelection<PVInstance> >(static_cast<const ServiceProvider*>(dataModel));
		bool result = selected->size() == 1;
		return result;
	}

	// Enabled when exactly one object is selected.
	bool WatchCameraCommand::isEnabled() const
	{
		if (!(selection->size() > 0))
			return false;
		FilteredSelection<PVInstance>* selected =
		    ServiceProvider::create<FilteredSelection<PVInstance> >(static_cast<const ServiceProvider*>(dataModel));
		bool result = selected->size() == 1;
		return result;
	}

	bool AttachCameraCommand::isChecked() const
	{
		Camera* camera = workspace->getCamera();
		return camera->getCameraType() == Camera::ATTACH_CAMERA;
	}

	bool TrackCameraCommand::isChecked() const
	{
		Camera* camera = workspace->getCamera();
		return camera->getCameraType() == Camera::TRACK_CAMERA;
	}

	bool FollowCameraCommand::isChecked() const
	{
		Camera* camera = workspace->getCamera();
		return camera->getCameraType() == Camera::FOLLOW_CAMERA;
	}

	bool WatchCameraCommand::isChecked() const
	{
		Camera* camera = workspace->getCamera();
		return camera->getCameraType() == Camera::WATCH_CAMERA;
	}

	// Removes the selected instances from the tree and records an undo point.
	void DeleteBase::doIt(IDataState* state)
	{
		checkRunPermissions(dataModel);
		Selection* current = ServiceProvider::create<Selection>(static_cast<const ServiceProvider*>(dataModel));
		if (current->size() > 0)
		{
			typedef std::vector<boost::shared_ptr<Instance> > Instances;
			boost::shared_ptr<const Instances> list = current->selection.read();
			if (list)
				for (Instances::const_iterator i = list->begin(); i != list->end(); ++i)
				{
					boost::shared_ptr<Instance> child = *i;
					if (!dynamic_cast<Workspace*>(child.get()) && !dynamic_cast<Network::Players*>(child.get()))
						child->setParent(NULL);
				}
			Soundscape::SoundService* sound =
			    ServiceProvider::create<Soundscape::SoundService>(static_cast<const ServiceProvider*>(dataModel));
			sound->playSound(PAGE_SOUND);
			recordCameraHistory(getName().c_str(), workspace.get());
			state->setDirty(true);
		}
	}

	void __cdecl cannotSelect(boost::shared_ptr<Instance> instance)
	{
		PartInstance::setLocked(instance.get(), true);
	}

	// Locks the selected objects and clears the selection.
	void CanNotSelectCommand::doIt(IDataState* state)
	{
		checkRunPermissions(dataModel);
		FilteredSelection<PVInstance>* current =
		    ServiceProvider::create<FilteredSelection<PVInstance> >(static_cast<const ServiceProvider*>(dataModel));
		std::for_each(selection->selection->begin(), selection->selection->end(), cannotSelect);
		current->rootSelection->clearSelection();
		recordCameraHistory(getName().c_str(), workspace.get());
		state->setDirty(true);
	}

	G3D::Matrix3 TiltSelectionVerb::getRotationAxis()
	{
		return Math::matrixTiltQuadrant(Math::toYAxisQuadrant(workspace->getGCamera().getCoordinateFrame()));
	}
}

bool RBX::Verb::isEnabled() const
{
	return true;
}

bool RBX::Verb::isChecked() const
{
	return false;
}

bool RBX::EditSelectionVerb::isEnabled() const
{
	return selection->size() > 0;
}

namespace RBX
{
	// Reports whether an instance has the named boolean property set to true.
	bool __cdecl testBooleanProperty(const Name* name, boost::shared_ptr<Instance> item)
	{
		Reflection::PropertyIterator iter = item->findProperty(*name);
		if (iter != item->properties_end() &&
		    dynamic_cast<const Reflection::TypedPropertyDescriptor<bool>*>(&iter.getDescriptor()))
			if ((*iter).getValue<bool>())
				return true;
		return false;
	}

	struct SetBooleanProperty
	{
		const Name* name;
		bool value;

		SetBooleanProperty(const Name* n, bool v) : name(n), value(v) {}

		void operator()(boost::shared_ptr<Instance>) const;
	};

	// Sets the named boolean property on an instance if it differs.
	void SetBooleanProperty::operator()(boost::shared_ptr<Instance> item) const
	{
		Reflection::PropertyIterator iter = item->findProperty(*name);
		if (iter != item->properties_end() &&
		    dynamic_cast<const Reflection::TypedPropertyDescriptor<bool>*>(&iter.getDescriptor()))
			if ((*iter).getValue<bool>() != value)
				(*iter).setValue<bool>(value);
	}

	// Toggles a boolean property across the whole selection.
	void BoolPropertyVerb::doIt(IDataState* state)
	{
		checkRunPermissions(dataModel);
		bool value = !isChecked();
		std::for_each(
		    selection->selection->begin(), selection->selection->end(), SetBooleanProperty(&propertyName, value));
		recordCameraHistory(propertyName.c_str(), dataModel);
		state->setDirty(true);
	}

	bool BoolPropertyVerb::isChecked() const
	{
		return std::find_if(selection->selection->begin(), selection->selection->end(),
		           boost::bind(testBooleanProperty, &propertyName, _1)) != selection->selection->end();
	}

	// Points the camera at the centre of the selection.
	void CameraCenterCommand::doIt(IDataState* state)
	{
		ServiceClient<FilteredSelection<PVInstance> > selection(workspace);
		G3D::Vector3 center;
		if (selection->size() >= 1)
		{
			const std::vector<PVInstance*>& items = selection->items();
			Extents extents = items[0]->getExtentsWorld();
			for (size_t i = 1; i < items.size(); ++i)
				extents.unionWith(items[i]->getExtentsWorld());
			center = extents.center();
		}
		else
			center = G3D::Vector3::zero();
		workspace->getCamera()->setCameraType(Camera::FIXED_CAMERA);
		workspace->getCamera()->setCameraFocus(G3D::CoordinateFrame(center));
		ServiceProvider::create<Soundscape::SoundService>(static_cast<Instance*>(workspace))->playSound(STEP_SOUND);
		state->setDirty(true);
		state->setDirty(true);
	}

	bool FixedCameraCommand::isChecked() const
	{
		Camera* camera = workspace->getCamera();
		return camera->getCameraType() == Camera::FIXED_CAMERA;
	}

	void FixedCameraCommand::doIt(IDataState* state)
	{
		workspace->getCamera()->setCameraType(Camera::FIXED_CAMERA);
		recordCameraHistory(getName().c_str(), workspace);
		state->setDirty(true);
	}

	bool CameraPanLeftCommand::isEnabled() const
	{
		return true;
	}

	bool CameraPanRightCommand::isEnabled() const
	{
		return true;
	}

	bool CameraZoomExtentsCommand::isEnabled() const
	{
		return true;
	}

	// Frames the camera to fit the selection, or the whole world.
	void CameraZoomExtentsCommand::doIt(IDataState* state)
	{
		ServiceClient<FilteredSelection<PVInstance> > selection(workspace);
		Extents extents;
		if (selection->size() >= 1)
		{
			const std::vector<PVInstance*>& items = selection->items();
			extents = items[0]->getExtentsWorld();
			for (size_t i = 1; i < items.size(); ++i)
				extents.unionWith(items[i]->getExtentsWorld());
			workspace->getCamera()->setCameraType(Camera::FIXED_CAMERA);
			workspace->getCamera()->zoomExtents(extents, workspace->getViewPort(), Camera::ZOOM_IN_OR_OUT);
			ServiceProvider::create<Soundscape::SoundService>(static_cast<Instance*>(workspace))->playSound(STEP_SOUND);
			state->setDirty(true);
			recordCameraHistory(getName().c_str(), workspace);
			state->setDirty(true);
			return;
		}
		G3D::Vector3::zero();
		workspace->getCamera()->zoomExtents(workspace->getViewPort());
		ServiceProvider::create<Soundscape::SoundService>(static_cast<Instance*>(workspace))->playSound(STEP_SOUND);
		state->setDirty(true);
	}

	// Returns the first selected item matching a test.
	template <class T>
	T* FilteredSelection<T>::findFirst(bool (*predicate)(T*))
	{
		typename std::vector<T*>::iterator found =
		    std::find_if(filteredSelection.begin(), filteredSelection.end(), predicate);
		if (found != filteredSelection.end())
			return *found;
		return NULL;
	}

	void EngineStatsCommand::doIt(IDataState*)
	{
		dataModel->getWorkspace()->getWorld()->getContactManager().doStats();
	}

	struct UngroupOperation
	{
		std::vector<Instance*>* children;
		bool* changed;

		UngroupOperation(std::vector<Instance*>& c, bool& b) : children(&c), changed(&b) {}

		void operator()(const boost::shared_ptr<Instance>&) const;
	};

	// Moves a model's children out to its parent and removes the empty model.
	void UngroupOperation::operator()(const boost::shared_ptr<Instance>& item) const
	{
		if (item->numChildren() > 0)
		{
			for (unsigned int i = 0; i < item->numChildren(); ++i)
			{
				Instance* child = item->getChild(i);
				children->push_back(child);
			}
			item->promoteChildren();
			item->setParent(NULL);
			*changed = true;
		}
	}

	// Turns glue surfaces into welds on a part and its descendants.
	void weldInstance(boost::shared_ptr<Instance> value)
	{
		PartInstance* part = dynamic_cast<PartInstance*>(value.get());
		if (part)
		{
			Surfaces& surfaces = part->getSurfaces();
			for (int i = 0; i < 6; ++i)
				if (surfaces[static_cast<NormalId>(i)].getSurfaceType() == GLUE)
					surfaces[static_cast<NormalId>(i)].setSurfaceType(WELD);
		}
		if (value->children)
			std::for_each(value->children->begin(), value->children->end(), boost::bind(weldInstance, _1));
	}

	// Turns weld surfaces back into studs on a part and its descendants.
	void snapInstance(boost::shared_ptr<Instance> value)
	{
		PartInstance* part = dynamic_cast<PartInstance*>(value.get());
		if (part)
		{
			Surfaces& surfaces = part->getSurfaces();
			for (int i = 0; i < 6; ++i)
				if (surfaces[static_cast<NormalId>(i)].getSurfaceType() == WELD)
					surfaces[static_cast<NormalId>(i)].setSurfaceType(STUDS);
		}
		if (value->children)
			std::for_each(value->children->begin(), value->children->end(), boost::bind(snapInstance, _1));
	}

	// Groups the selection into a model and selects it.
	void GroupSelectionVerb::doIt(IDataState* state)
	{
		checkRunPermissions(dataModel);
		Selection* current = ServiceProvider::create<Selection>(static_cast<const ServiceProvider*>(dataModel));
		Instance* group = workspace->group(current->selection->begin(), current->selection->end()).get();
		current->setSelection(group);
		Soundscape::SoundService* sound =
		    ServiceProvider::create<Soundscape::SoundService>(static_cast<const ServiceProvider*>(dataModel));
		sound->playSound(PING_SOUND);
		recordCameraHistory(getName().c_str(), workspace.get());
		state->setDirty(true);
	}

	void weldInstance(boost::shared_ptr<Instance>);
	void snapInstance(boost::shared_ptr<Instance>);

	// Welds the glued faces of the selection.
	void WeldSelectionVerb::doIt(IDataState* state)
	{
		checkRunPermissions(dataModel);
		ServiceProvider::create<Selection>(static_cast<const ServiceProvider*>(dataModel));
		std::for_each(selection->selection->begin(), selection->selection->end(), boost::bind(weldInstance, _1));
		Soundscape::SoundService* sound =
		    ServiceProvider::create<Soundscape::SoundService>(static_cast<const ServiceProvider*>(dataModel));
		sound->playSound(PING_SOUND);
		recordCameraHistory(getName().c_str(), workspace.get());
		state->setDirty(true);
	}

	void weldInstance(boost::shared_ptr<Instance>);
	void snapInstance(boost::shared_ptr<Instance>);

	// Removes welds from the selection, restoring studs.
	void SnapSelectionVerb::doIt(IDataState* state)
	{
		checkRunPermissions(dataModel);
		ServiceProvider::create<Selection>(static_cast<const ServiceProvider*>(dataModel));
		std::for_each(selection->selection->begin(), selection->selection->end(), boost::bind(snapInstance, _1));
		Soundscape::SoundService* sound =
		    ServiceProvider::create<Soundscape::SoundService>(static_cast<const ServiceProvider*>(dataModel));
		sound->playSound(PING_SOUND);
		recordCameraHistory(getName().c_str(), workspace.get());
		state->setDirty(true);
	}

	// Raises the selection by one step.
	void MoveUpSelectionVerb::doIt(IDataState* state)
	{
		checkRunPermissions(dataModel);
		FilteredSelection<PVInstance>* selected =
		    ServiceProvider::create<FilteredSelection<PVInstance> >(static_cast<const ServiceProvider*>(dataModel));
		if (selected->size() > 0)
		{
			MegaDragger dragger(NULL, selected->items(), workspace.get());
			dragger.startDragging();
			dragger.safeMoveNoDrop(G3D::Vector3(0.0f, moveUpHeight, 0.0f));
			dragger.finishDragging();
			ServiceProvider::create<Soundscape::SoundService>(static_cast<const ServiceProvider*>(dataModel))
			    ->playSound(CLICK_SOUND);
			workspace->raiseDrawChanged();
			recordCameraHistory(getName().c_str(), workspace.get());
			state->setDirty(true);
		}
	}

	// Lowers the selection by one step, stopping on obstacles.
	void MoveDownSelectionVerb::doIt(IDataState* state)
	{
		checkRunPermissions(dataModel);
		FilteredSelection<PVInstance>* selected =
		    ServiceProvider::create<FilteredSelection<PVInstance> >(static_cast<const ServiceProvider*>(dataModel));
		if (selected->size() > 0)
		{
			MegaDragger dragger(NULL, selected->items(), workspace.get());
			dragger.startDragging();
			G3D::Vector3 moved = dragger.safeMoveNoDrop(G3D::Vector3(0.0f, -1.2f, 0.0f));
			dragger.finishDragging();
			ServiceProvider::create<Soundscape::SoundService>(static_cast<const ServiceProvider*>(dataModel))
			    ->playSound(moved.y != 0 ? CLICK_SOUND : BOING_SOUND);
			workspace->raiseDrawChanged();
			recordCameraHistory(getName().c_str(), workspace.get());
			state->setDirty(true);
		}
	}

	// Rotates the items together about an axis.
	void RotateAxisCommand::rotateAboutAxis(const G3D::Matrix3& axis, const std::vector<PVInstance*>& items)
	{
		if (!items.empty())
		{
			MegaDragger dragger(NULL, items, workspace.get());
			dragger.startDragging();
			dragger.safeRotate(axis);
			dragger.finishDragging();
			workspace->raiseDrawChanged();
		}
	}

	// Rotates the selection about this command's axis with a click sound.
	void RotateAxisCommand::doIt(IDataState* state)
	{
		checkRunPermissions(dataModel);
		FilteredSelection<PVInstance>* selected =
		    ServiceProvider::create<FilteredSelection<PVInstance> >(static_cast<const ServiceProvider*>(dataModel));
		rotateAboutAxis(getRotationAxis(), selected->items());
		ServiceProvider::create<Soundscape::SoundService>(static_cast<const ServiceProvider*>(dataModel))
		    ->playSound(CLICK_SOUND);
		workspace->raiseDrawChanged();
		recordCameraHistory(getName().c_str(), dataModel);
		state->setDirty(true);
	}

	// Ungroups the selected models and selects what was inside.
	void UngroupSelectionVerb::doIt(IDataState* state)
	{
		checkRunPermissions(dataModel);
		FilteredSelection<ModelInstance>* models =
		    ServiceProvider::create<FilteredSelection<ModelInstance> >(static_cast<const ServiceProvider*>(dataModel));
		std::vector<boost::shared_ptr<Instance> > stable;
		for (std::vector<ModelInstance*>::const_iterator iter = models->items().begin(); iter != models->items().end();
		    ++iter)
		{
			Instance* current = *iter;
			stable.push_back(current->shared_from_this());
		}
		std::vector<Instance*> children;
		bool changed = false;
		std::for_each(stable.begin(), stable.end(), UngroupOperation(children, changed));
		if (changed)
		{
			models->rootSelection->setSelection(children.begin(), children.end());
			ServiceProvider::create<Soundscape::SoundService>(static_cast<const ServiceProvider*>(dataModel))
			    ->playSound(PING_SOUND);
		}
		recordCameraHistory(getName().c_str(), workspace.get());
		state->setDirty(true);
	}

	struct DifferentController
	{
		Controller::ControllerType value;

		explicit DifferentController(Controller::ControllerType value) : value(value) {}

		bool operator()(PVInstance* item) const
		{
			return item->getControllerType() != value;
		}
	};

	static void setController(Controller::ControllerType value, PVInstance* item)
	{
		item->setControllerType(value);
	}

	struct ApplyController
	{
		void (*fn)(Controller::ControllerType, PVInstance*);
		Controller::ControllerType value;

		explicit ApplyController(Controller::ControllerType value) : fn(setController), value(value) {}

		void operator()(PVInstance* item) const
		{
			fn(value, item);
		}
	};

	// Returns the first selected item whose controller differs from the given one.
	template <class T>
	T* FilteredSelection<T>::findDifferent(Controller::ControllerType value)
	{
		typename std::vector<T*>::iterator found =
		    std::find_if(filteredSelection.begin(), filteredSelection.end(), DifferentController(value));
		return found != filteredSelection.end() ? *found : NULL;
	}

	// Assigns a controller type to the selection, or clears it if all already have it.
	void ControllerCommand::applyController(int type)
	{
		FilteredSelection<PVInstance>* selected =
		    ServiceProvider::create<FilteredSelection<PVInstance> >(static_cast<const ServiceProvider*>(dataModel));
		Controller::ControllerType desired = static_cast<Controller::ControllerType>(type);
		Controller::ControllerType value = selected->findDifferent(desired) ? desired : Controller::NO_CONTROLLER;
		std::for_each(selected->items().begin(), selected->items().end(), ApplyController(value));
	}

	// Toggles the primary controller on the selection.
	void PrimaryControllerCommand::doIt(IDataState* state)
	{
		applyController(1);
		recordCameraHistory(getName().c_str(), workspace.get());
		state->setDirty(true);
	}

	// Toggles the secondary controller on the selection.
	void SecondaryControllerCommand::doIt(IDataState* state)
	{
		applyController(2);
		recordCameraHistory(getName().c_str(), workspace.get());
		state->setDirty(true);
	}

	// Enabled when the local player's backpack has items.
	bool ClearBackpack::isEnabled() const
	{
		Network::Player* player = Network::Players::findLocalPlayer(dataModel);
		if (player)
		{
			Backpack* backpack = player->getPlayerBackpack();
			if (backpack)
				return backpack->numChildren() > 0;
		}
		return false;
	}

	// Empties the local player's backpack.
	void ClearBackpack::doIt(IDataState*)
	{
		checkRunPermissions(dataModel);
		if (Network::Player* player = Network::Players::findLocalPlayer(dataModel))
			player->getPlayerBackpack()->removeAllChildren();
	}

	// Enabled when the starter pack has items.
	bool ClearStarterpack::isEnabled() const
	{
		if (dataModel)
		{
			StarterPackService* starter =
			    ServiceProvider::find<StarterPackService>(static_cast<const ServiceProvider*>(dataModel));
			if (starter)
				return starter->numChildren() > 0;
		}
		return false;
	}

	// Empties the starter pack.
	void ClearStarterpack::doIt(IDataState*)
	{
		checkRunPermissions(dataModel);
		StarterPackService* starter =
		    ServiceProvider::find<StarterPackService>(static_cast<const ServiceProvider*>(dataModel));
		if (starter)
			starter->removeAllChildren();
	}

	char sFillTool[] = "Fill";
	char sDropperTool[] = "Dropper";
	char sModelSetPrimaryPartTool[] = "ModelSetPrimaryPart";

	const std::string FillTool::getCursorName() const
	{
		return "FillCursor";
	}

	MouseCommand* FillTool::isSticky() const
	{
		return new FillTool(workspace);
	}

	const std::string DropperTool::getCursorName() const
	{
		return "DropperCursor";
	}

	// Paints the clicked part, plays a sound and records an undo step.
	MouseCommand* FillTool::onMouseDown(const UIEvent& input)
	{
		if (PartInstance* part = getPart(input, NULL))
		{
			part->setColor(color.get());
			ServiceProvider::create<Soundscape::SoundService>(workspace)->playSound(SPLAT_SOUND);
			recordCameraHistory(getName().c_str(), workspace);
			workspace->getDataState().setDirty(true);
		}
		return NULL;
	}

	// Picks the clicked part's colour as the fill colour.
	MouseCommand* DropperTool::onMouseDown(const UIEvent& input)
	{
		if (PartInstance* part = getPart(input, NULL))
		{
			FillTool::color.set(part->getColor());
			ServiceProvider::create<Soundscape::SoundService>(workspace)->playSound(CLICK_SOUND);
		}
		return NULL;
	}

	// Makes the clicked part its model's primary part.
	MouseCommand* ModelSetPrimaryPartTool::onMouseDown(const UIEvent& input)
	{
		if (PartInstance* part = getPart(input, NULL))
			if (ModelInstance* model = dynamic_cast<ModelInstance*>(part->getTopLevelPVParent()))
				model->setPrimaryPart(part);
		return NULL;
	}

	template<>
	const Name& Named<PartTool, sFillTool>::getName() const
	{
		return NativeToolName<FillTool>::get();
	}

	template<>
	const Name& Named<PartTool, sDropperTool>::getName() const
	{
		return NativeToolName<DropperTool>::get();
	}

	template<>
	const Name& Named<PartTool, sModelSetPrimaryPartTool>::getName() const
	{
		return NativeToolName<ModelSetPrimaryPartTool>::get();
	}

	FillToolColor::FillToolColor() {}

	FillToolColor FillTool::color;

}
