// Tool.cpp
// Tool equip/activate lifecycle and ToolMouseCommand input forwarding.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "ViewNew/PartChunk.h"
#include "RenderLib/ViewBase.h"
#include "script/ScriptContext.h"
#include "util/Sound.h"
#include "AppDraw/DrawAdorn.h"
#include "RenderLib/TextureProxy.h"
#include "v8tree/ServiceFind.h"
#include "v8datamodel/SpecialShape.h"
#include "v8datamodel/Lighting.h"
#include "v8datamodel/Sky.h"
#include "v8datamodel/Sparkles.h"
#include "v8datamodel/FlagStandService.h"
#include "v8datamodel/FlagStand.h"
#include "v8datamodel/Flag.h"
#include "v8datamodel/DebrisService.h"
#include "humanoid/Humanoid.h"
#include "Network/Players.h"
#include "v8datamodel/SpawnLocation.h"
#include "v8datamodel/SpawnerService.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/ForceField.h"
#include "v8datamodel/Seat.h"
#include "v8world/Assembly.h"
#include "v8datamodel/Teams.h"
#include "v8datamodel/Feature.h"
#include "AppDraw/Draw.h"
#include "v8datamodel/ChangeHistoryService.h"
#include "v8datamodel/Visit.h"
#include "v8datamodel/GameSettings.h"
#include "reflection/Metadata.h"
#include "v8datamodel/Mouse.h"
#include "v8datamodel/Backpack.h"
#include "tool/DragUtilities.h"
#include "v8datamodel/ScriptMouseCommand.h"
#include "StandardVerbs.h"
#include "tool/DecalTool.h"
#include "v8datamodel/LocalBackpack.h"
#include "v8datamodel/DataModel.h"

namespace RBX
{
	namespace Soundscape { class SoundId; }
	namespace Reflection
	{
		template<> inline const Type& Type::singleton<TextureId>() { return Type::singleton<ContentId>(); }
		template<> inline const Type& Type::singleton<Soundscape::SoundId>() { return Type::singleton<ContentId>(); }
	}

	extern char sToolMouseCommand[]; // 2008 RTTI names mangle the template arg as 3PADA (char[], .data), see ??_R0 Described<...>

	class Tool;

	class ToolMouseCommand : public Named<ScriptMouseCommand, sToolMouseCommand>
	{
	private:
		boost::shared_ptr<Tool> tool;

		void updateTargetPoint(const UIEvent& uiEvent);
	public:
		ToolMouseCommand(Workspace* workspace, Tool* tool);
		virtual ~ToolMouseCommand();
		virtual MouseCommand* onMouseDown(const UIEvent& uiEvent);
		virtual void onMouseHover(const UIEvent& uiEvent);
		virtual void onMouseIdle(const UIEvent& uiEvent);
		virtual MouseCommand* onMouseUp(const UIEvent& uiEvent);
		// No getMouse override: the ToolMouseCommand vtable 0084183c has the same 16 slots as ScriptMouseCommand's
		// 0084a894, and Tool::getMouse 005ff680 calls the inherited non-virtual ScriptMouseCommand::getMouse 005cf8d0
		// directly (005ff6c7).
	};

	extern Reflection::PropDescriptor<Tool, G3D::CoordinateFrame> prop_Grip;
	extern Reflection::SignalDesc<Tool, void(boost::shared_ptr<Instance>)> event_Equipped;
	extern Reflection::SignalDesc<Tool, void(void)> event_Unequipped;
	extern Reflection::SignalDesc<Tool, void(void)> event_Activated;
	extern Reflection::SignalDesc<Tool, void(void)> event_Deactivated;

	Tool::ToolState Tool::computeDesiredState(Instance* testParent)
	{
		Humanoid* humanoid = Humanoid::modelIsCharacter(testParent);
		if (!humanoid)
			return IN_WORKSPACE;

		if (!humanoid->getTorso())
			return IN_CHARACTER;

		if (!humanoid->findRightArm() || !humanoid->findRightShoulder())
			return HAS_TORSO;

		return EQUIPPED;
	}

	// False if the character holds a tool that cannot currently be unequipped.
	bool Tool::characterCanUnequipTool(ModelInstance* character)
	{
		if (character && Humanoid::modelIsCharacter(character))
		{
			Tool* tool = character->findFirstChildOfType<Tool>();
			if (tool)
				return tool->canUnequip();
		}

		return true;
	}

	void Tool::render3dSelect(Adorn* adorn, SelectState selectState)
	{
		for (size_t i = 0; i < numChildren(); i++)
		{
			if (IRenderable* renderable = dynamic_cast<IRenderable*>(getChild(i)))
				renderable->render3dSelect(adorn, selectState);
		}
	}

	void Tool::onLocalClicked()
	{
		Network::Player* localPlayer = Network::Players::findLocalPlayer(this);
		if (localPlayer && characterCanUnequipTool(localPlayer->getCharacter()))
		{
			if (getParent() == localPlayer->getPlayerBackpack())
			{
				moveAllToolsToBackpack(localPlayer);
				setParent(localPlayer->getCharacter());
			}
			else
			{
				setParent(localPlayer->getPlayerBackpack());
			}
		}
	}

	// Puts the tool back in the local player's backpack when another tool is clicked.
	void Tool::onLocalOtherClicked()
	{
		Network::Player* localPlayer = Network::Players::findLocalPlayer(this);
		if (localPlayer && characterCanUnequipTool(localPlayer->getCharacter()))
		{
			if (getParent() != localPlayer->getPlayerBackpack())
			{
				setParent(localPlayer->getPlayerBackpack());
			}
		}
	}

	void Tool::moveAllToolsToBackpack(Network::Player* player)
	{
		if (player && player->getCharacter())
		{
			ModelInstance* character = player->getCharacter();

			while (Tool* tool = character->findFirstChildOfType<Tool>())
			{
				tool->setParent(player->getPlayerBackpack());
			}
		}
	}

	// Gives a tool lying in the world to the player whose character touches its handle.
	void Tool::onEvent_HandleTouched(boost::shared_ptr<Instance> other)
	{
		if (backendToolState == IN_WORKSPACE)
		{
			Instance* character = other->getParent();

			if (computeDesiredState(character) == EQUIPPED &&
			    characterCanUnequipTool(dynamic_cast<ModelInstance*>(character)))
			{
				if (Network::Player* player = Network::Players::getPlayerFromCharacter(character))
				{
					if (canBePickedUpByPlayer(player))
					{
						moveAllToolsToBackpack(player);
						setParent(character);
					}
				}
			}
		}
	}

	// Welds the handle to the character's right arm when the tool is equipped.
	void Tool::upTo_Equipped()
	{
		handleTouched.disconnect();

		std::vector<boost::weak_ptr<PartInstance> > parts;
		PartInstance::findParts(this, parts);
		DragUtilities::unJoinFromOutsiders(parts);

		Humanoid* humanoid = Humanoid::modelIsCharacter(getParent());
		PartInstance* arm = humanoid->getRightArm();
		PartInstance* handle = const_cast<PartInstance*>(getHandleConst());
		if (handle)
			handle->setCanCollide(false);

		buildWeld(arm, handle, humanoid->getRightArmGrip(), grip, "RightGrip");
	}

	// Changes the local tool state, firing the equip and activation events for the transition.
	void Tool::setBackendToolStateNoReplicate(int value)
	{
		ToolState state = (ToolState)value;

		if (backendToolState < EQUIPPED && state >= EQUIPPED)
		{
			onEquipping();
			event_Equipped.fire(this, getMouse());
		}

		if (state == ACTIVATED)
			event_Activated.fire(this);

		if (backendToolState == ACTIVATED)
			event_Deactivated.fire(this);

		if (backendToolState >= EQUIPPED && state < EQUIPPED)
		{
			event_Unequipped.fire(this);

			if (toolMouseCommand)
			{
				toolMouseCommand = NULL;
				workspace->setDefaultMouseCommand();
				workspace = NULL;
			}
		}

		backendToolState = state;
	}

	// Updates the tool state when it moves between the workspace, backpacks and characters.
	// onAncestorChanged.
	void Tool::onAncestorChanged(const AncestorChanged& event)
	{
		ToolState oldState = backendToolState;

		const ServiceProvider* oldProvider = ServiceProvider::findServiceProvider(event.oldParent);
		const ServiceProvider* newProvider = ServiceProvider::findServiceProvider(event.newParent);

		if (oldProvider)
		{
			if (Network::Players::backendProcessing(oldProvider, true))
				setDesiredState(NOTHING, oldProvider);
			else
				setBackendToolStateNoReplicate(NOTHING);
		}

		Instance::onAncestorChanged(event);

		if (newProvider)
		{
			if (Network::Players::backendProcessing(newProvider, true))
			{
				rebuildBackendState();
			}
			else if (getParent() == Network::Players::findLocalCharacter(this))
			{
				if (oldState >= EQUIPPED)
					setBackendToolStateNoReplicate(HAS_TORSO);

				setBackendToolStateNoReplicate(EQUIPPED);
			}
		}
	}

	// Sets the grip offset and applies it to the existing weld.
	// setGrip.
	void Tool::setGrip(const G3D::CoordinateFrame& value)
	{
		if (value != grip)
		{
			grip = value;

			if (Workspace* workspace = ServiceProvider::find<Workspace>(this))
				workspace->raiseDrawChanged();

			raisePropertyChanged(prop_Grip);

			if (weld)
				weld->setC1(grip);
		}
	}

	const char sTool[] = "Tool"; // 008416d0 (classDescriptor 005c3810, constructor setName)

	// INFERRED: prop_Grip and the event_* descriptors have external linkage.
	Reflection::PropDescriptor<Tool, G3D::CoordinateFrame> prop_Grip(
	    "Grip", "Appearance", &Tool::getGrip, &Tool::setGrip, Reflection::PropertyDescriptor::STREAMING);
	static Reflection::PropDescriptor<Tool, G3D::Vector3> prop_GripPos(
	    "GripPos", "Appearance", &Tool::getGripPos, &Tool::setGripPos, Reflection::PropertyDescriptor::UI);
	static Reflection::PropDescriptor<Tool, G3D::Vector3> prop_GripForward(
	    "GripForward", "Appearance", &Tool::getGripForward, &Tool::setGripForward, Reflection::PropertyDescriptor::UI);
	static Reflection::PropDescriptor<Tool, G3D::Vector3> prop_GripUp(
	    "GripUp", "Appearance", &Tool::getGripUp, &Tool::setGripUp, Reflection::PropertyDescriptor::UI);
	static Reflection::PropDescriptor<Tool, G3D::Vector3> prop_GripRight(
	    "GripRight", "Appearance", &Tool::getGripRight, &Tool::setGripRight, Reflection::PropertyDescriptor::UI);
	extern "C" Reflection::PropDescriptor<Tool, int> prop_BackendToolState("BackendToolState", "Appearance",
	    &Tool::getBackendToolState, &Tool::setBackendToolState, Reflection::PropertyDescriptor::STREAMING);
	Reflection::PropDescriptor<Tool, int> prop_FrontendActivationState("ActivationState", "Appearance",
	    &Tool::getFrontendActivationState, &Tool::setFrontendActivationState,
	    Reflection::PropertyDescriptor::STREAMING);
	Reflection::BoundProp<bool, 1> Tool::prop_Enabled(
	    "Enabled", "State", &Tool::enabled, Reflection::PropertyDescriptor::STANDARD);
	Reflection::SignalDesc<Tool, void(boost::shared_ptr<Instance>)> event_Equipped("Equipped", "mouse");
	Reflection::SignalDesc<Tool, void(void)> event_Unequipped("Unequipped");
	Reflection::SignalDesc<Tool, void(void)> event_Activated("Activated");
	Reflection::SignalDesc<Tool, void(void)> event_Deactivated("Deactivated");

	// Loads a property from XML but ignores the saved tool state properties.
	// readProperty.
	void Tool::readProperty(const XmlElement* propertyElement, IReferenceBinder& binder)
	{
		const Name* name = NULL;
		if (const XmlAttribute* attrib = propertyElement->findAttribute(name_name))
		{
			if (attrib->getValue(name))
			{
				if (name->name == "BackendToolState" || name->name == "ActivationState")
					return;
			}
		}

		Instance::readProperty(propertyElement, binder);
	}

	__declspec(noinline) void Tool::downFrom_InCharacter()
	{
		characterChildAdded.disconnect();
		characterChildRemoved.disconnect();
	}

	__declspec(noinline) void Tool::downFrom_HasTorso()
	{
		torsoChildAdded.disconnect();
		torsoChildRemoved.disconnect();
	}

	const G3D::Vector3 Tool::getGripPos() const
	{
		return grip.translation;
	}

	const G3D::Vector3 Tool::getGripForward() const
	{
		return grip.lookVector();
	}

	const G3D::Vector3 Tool::getGripUp() const
	{
		return grip.upVector();
	}

	const G3D::Vector3 Tool::getGripRight() const
	{
		return grip.rightVector();
	}

	const PartInstance* Tool::getHandleConst() const
	{
		return dynamic_cast<PartInstance*>(findFirstChildByName("Handle"));
	}

	PartInstance* Tool::getHandle()
	{
		return const_cast<PartInstance*>(getHandleConst());
	}

	const G3D::CoordinateFrame Tool::getLocation() const
	{
		const PartInstance* handle = getHandleConst();
		return handle ? handle->getCoordinateFrame() : G3D::CoordinateFrame();
	}

	Tool::~Tool() {}

	// Sets and replicates the tool's backend state.
	void Tool::setBackendToolState(int value)
	{
		if (value != backendToolState)
		{
			setBackendToolStateNoReplicate(value);
			raisePropertyChanged(prop_BackendToolState);
		}
	}

	// computeDesiredState() is inlined into rebuildBackendState.
	Tool::ToolState Tool::computeDesiredState()
	{
		if (!getHandleConst())
			return NOTHING;

		if (!Workspace::contextInWorkspace(this))
			return HAS_HANDLE;

		return computeDesiredState(getParent());
	}

	void Tool::rebuildBackendState()
	{
		ToolState desiredState = computeDesiredState();
		setDesiredState(desiredState, ServiceProvider::findServiceProvider(this));
	}

	void Tool::onEvent_RemovedBackend(boost::shared_ptr<Instance> child)
	{
		if (ServiceProvider::findServiceProvider(this) && child.get() != this)
		{
			if (child.get() == weld.get())
				setDesiredState(HAS_TORSO, ServiceProvider::findServiceProvider(this));

			rebuildBackendState();
		}
	}

	// Listens for touches on the handle, or disconnects if there is no handle.
	void Tool::connectTouchEvent()
	{
		if (const PartInstance* handle = getHandleConst())
		{
			handleTouched = PartInstance::event_Touched.connect(
			    const_cast<PartInstance*>(handle), boost::bind(&Tool::onEvent_HandleTouched, this, _1), 10);
		}
		else
		{
			handleTouched.disconnect();
		}
	}

	// Removes the grip weld on unequip and drops the handle in front of the character.
	void Tool::downFrom_Equipped()
	{
		ModelInstance* character = NULL;

		if (weld)
		{
			if (PartInstance* part0 = weld->getPart0())
				character = dynamic_cast<ModelInstance*>(part0->getParent());

			weld->setParent(NULL);
			weld.reset();
		}

		if (PartInstance* handle = getHandle())
		{
			handle->setCanCollide(true);

			if (Humanoid::modelIsCharacter(character))
			{
				G3D::CoordinateFrame cf = character->getLocation();
				G3D::Vector3 pos = cf.translation;
				pos.y += 4;
				pos += cf.lookVector() * 8;

				handle->moveToPoint(pos);
				handle->setRotationalVelocity(G3D::Vector3(1, 1, 1));
			}
		}

		connectTouchEvent();
	}

	// For the local character, installs the tool's mouse command on the workspace.
	void Tool::onEquipping()
	{
		if (getParent() && getParent() == Network::Players::findLocalCharacter(this))
		{
			workspace = ServiceProvider::find<Workspace>(this);
			toolMouseCommand = new ToolMouseCommand(workspace, this);
			workspace->setMouseCommand(toolMouseCommand);
		}
	}

	void Tool::setGripPos(const G3D::Vector3& v)
	{
		setGrip(G3D::CoordinateFrame(grip.rotation, v));
	}

	void Tool::setGripForward(const G3D::Vector3& v)
	{
		G3D::CoordinateFrame c = grip;
		G3D::Vector3 oldX = c.rotation.getColumn(0);
		G3D::Vector3 oldY = c.rotation.getColumn(1);

		G3D::Vector3 z = -v.direction();
		G3D::Vector3 x = oldY.cross(z);
		x.unitize();

		G3D::Vector3 y = z.cross(x);
		y.unitize();

		c.rotation.setColumn(0, x);
		c.rotation.setColumn(1, y);
		c.rotation.setColumn(2, z);

		setGrip(c);
	}

	Tool::Tool() : backendToolState(NOTHING), frontendActivationState(0), toolMouseCommand(NULL), enabled(true)
	{
		setName(sTool);
	}

	// drawSelected inlines as backendToolState >= EQUIPPED (+0x1c4 >= 5).
	void Tool::setFrontendActivationState(int value)
	{
		int prevState = frontendActivationState;

		if (value > frontendActivationState)
		{
			frontendActivationState = value;
			raisePropertyChanged(prop_FrontendActivationState);

			if (ServiceProvider::findServiceProvider(this) && Network::Players::backendProcessing(this, true) &&
			    Tool::drawSelected())
			{
				if (value - 1 > prevState)
					setBackendToolState((value - 1) % 2 == 0 ? EQUIPPED : ACTIVATED);

				setBackendToolState(value % 2 == 0 ? EQUIPPED : ACTIVATED);
			}
		}
	}

	boost::shared_ptr<Mouse> Tool::getMouse()
	{
		boost::shared_ptr<Mouse> mouse;

		if (toolMouseCommand)
			mouse = toolMouseCommand->getMouse();
		else
			mouse = Creatable<Instance>::create<Mouse>();

		return mouse;
	}

	__declspec(noinline) void Tool::activate()
	{
		setFrontendActivationState(frontendActivationState + (frontendActivationState % 2) + 1);
	}

	__declspec(noinline) void Tool::deactivate()
	{
		setFrontendActivationState(frontendActivationState + ((frontendActivationState + 1) % 2) + 1);
	}

	void Tool::onEvent_AddedBackend(boost::shared_ptr<Instance> instance)
	{
		if (instance.get() != this)
			rebuildBackendState();
	}

	// Watches the character's children for changes while the tool is in the character.
	void Tool::upTo_InCharacter()
	{
		characterChildAdded =
		    Instance::event_childAdded.connect(getParent(), boost::bind(&Tool::onEvent_AddedBackend, this, _1), 10);
		characterChildRemoved =
		    Instance::event_childRemoved.connect(getParent(), boost::bind(&Tool::onEvent_RemovedBackend, this, _1), 10);
	}

	// Watches the torso's children for changes once the character has a torso.
	void Tool::upTo_HasTorso()
	{
		Humanoid* humanoid = Humanoid::modelIsCharacter(getParent());
		PartInstance* torso = humanoid->getTorso();

		torsoChildAdded =
		    Instance::event_childAdded.connect(torso, boost::bind(&Tool::onEvent_AddedBackend, this, _1), 10);
		torsoChildRemoved =
		    Instance::event_childRemoved.connect(torso, boost::bind(&Tool::onEvent_RemovedBackend, this, _1), 10);
	}

	// Rebuilds the grip rotation from a new up vector.
	void Tool::setGripUp(const G3D::Vector3& v)
	{
		G3D::CoordinateFrame c = grip;
		G3D::Vector3 col0 = c.rotation.getColumn(0);
		G3D::Vector3 oldZ = c.rotation.getColumn(2);

		G3D::Vector3 y = v.direction();
		G3D::Vector3 yc = y;
		G3D::Vector3 oldX = col0;

		G3D::Vector3 z = oldX.cross(yc);
		z.unitize();

		G3D::Vector3 yy = y;
		G3D::Vector3 zc = z;
		G3D::Vector3 x = yy.cross(zc);
		x.unitize();

		c.rotation.setColumn(0, x);
		c.rotation.setColumn(1, y);
		c.rotation.setColumn(2, z);

		setGrip(c);
	}

	// Rebuilds the grip rotation from a new right vector.
	void Tool::setGripRight(const G3D::Vector3& v)
	{
		G3D::CoordinateFrame c = grip;
		G3D::Vector3 col1 = c.rotation.getColumn(1);
		G3D::Vector3 oldZ = c.rotation.getColumn(2);

		G3D::Vector3 x = v.direction();
		G3D::Vector3 xc = x;
		G3D::Vector3 oldY = col1;

		G3D::Vector3 z = xc.cross(oldY);
		z.unitize();

		G3D::Vector3 xx = x;
		G3D::Vector3 zc = z;
		G3D::Vector3 y = zc.cross(xx);
		y.unitize();

		c.rotation.setColumn(0, x);
		c.rotation.setColumn(1, y);
		c.rotation.setColumn(2, z);

		setGrip(c);
	}

	// Moves all of a character's tools back into the workspace.
	void Tool::dropAll(ModelInstance* character)
	{
		Workspace* workspace = Workspace::findWorkspace(character);
		if (workspace)
		{
			Tool* tool = character->findFirstChildOfType<Tool>();
			while (tool)
			{
				tool->setParent(workspace);
				tool = character->findFirstChildOfType<Tool>();
			}
		}
	}

	template <>
	struct NativeToolText<DecalTool>
	{
		static const char* get()
		{
			return sDecalTool;
		}
	};

	template <>
	const Name& Named<SurfaceTool, sDecalTool>::getName() const
	{
		return NativeToolName<DecalTool>::get();
	}

	// INFERRED: ToolMouseCommand's name is declared through Name::declare<sToolMouseCommand> (Thunk_005fd800
	// instantiates callDoDeclare for it)
	template <>
	const Name& Named<ScriptMouseCommand, sToolMouseCommand>::getName() const
	{
		return Name::declare<sToolMouseCommand>();
	}

	void LocalBackpack::cycleUp() {}

	void LocalBackpack::cycleDown() {}

	// inline empty stand-ins reproduce the inlined-to-nothing switch cases and the original 7/6-entry
	// jump tables without redefining Tool members from the separate Tool.cpp unit.
	namespace
	{
		inline void emptyUpToWorkspace() {}

		inline void emptyUpToActivated() {}

		inline void emptyDownFromWorkspace() {}
	}

	// walk backendToolState one step at a time toward the desired state.
	// switch-on-backendToolState with all 7 up / 6 down enum cases.
	void Tool::setDesiredState(ToolState desiredState, const ServiceProvider* serviceProvider)
	{
		do
		{
			int next;

			if ((int)desiredState > (int)backendToolState)
			{
				switch (backendToolState)
				{
					case HAS_TORSO:
						upTo_Equipped();
						break;
					case IN_CHARACTER:
						upTo_HasTorso();
						break;
					case IN_WORKSPACE:
						upTo_InCharacter();
						break;
					case HAS_HANDLE:
						emptyUpToWorkspace();
						break;
					case NOTHING:
						connectTouchEvent();
						break;
					case EQUIPPED:
						emptyUpToActivated();
						break;
					case ACTIVATED:
						emptyUpToActivated();
						break;
				}
				next = (int)backendToolState + 1;
			}
			else if ((int)desiredState < (int)backendToolState)
			{
				switch (backendToolState)
				{
					case EQUIPPED:
						downFrom_Equipped();
						break;
					case HAS_TORSO:
						downFrom_HasTorso();
						break;
					case IN_CHARACTER:
						downFrom_InCharacter();
						break;
					case IN_WORKSPACE:
						emptyDownFromWorkspace();
						break;
					case HAS_HANDLE:
						handleTouched.disconnect();
						break; // downFrom_HasHandle() inlined
					case NOTHING:
						emptyDownFromWorkspace();
						break;
				}
				next = (int)backendToolState - 1;
			}
			else
			{
				continue;
			}

			if (next != (int)backendToolState)
			{
				setBackendToolStateNoReplicate(next);
				raisePropertyChanged(prop_BackendToolState);
			}
		} while ((int)desiredState != (int)backendToolState);
	}

	char sToolMouseCommand[] = "ToolMouseCommand";

	ToolMouseCommand::ToolMouseCommand(Workspace* workspace, Tool* tool) : Base(workspace), tool(shared_from(tool)) {}

	ToolMouseCommand::~ToolMouseCommand() {}

	void ToolMouseCommand::onMouseHover(const UIEvent& uiEvent)
	{
		updateTargetPoint(uiEvent);
		ScriptMouseCommand::onMouseHover(uiEvent);
	}

	void ToolMouseCommand::onMouseIdle(const UIEvent& uiEvent)
	{
		updateTargetPoint(uiEvent);
		ScriptMouseCommand::onMouseIdle(uiEvent);
	}

	// Activates the tool toward the clicked point.
	MouseCommand* ToolMouseCommand::onMouseDown(const UIEvent& uiEvent)
	{
		updateTargetPoint(uiEvent);
		tool->activate();
		return ScriptMouseCommand::onMouseDown(uiEvent);
	}

	// Deactivates the tool on mouse release.
	MouseCommand* ToolMouseCommand::onMouseUp(const UIEvent& uiEvent)
	{
		updateTargetPoint(uiEvent);
		tool->deactivate();
		return ScriptMouseCommand::onMouseUp(uiEvent);
	}

	// Sets the humanoid's aim point from the mouse, or along the ray if nothing is hit.
	void ToolMouseCommand::updateTargetPoint(const UIEvent& uiEvent)
	{
		G3D::Vector3 hitWorld;

		Humanoid* humanoid = Humanoid::getLocalHumanoidFromContext(tool.get());
		if (!humanoid)
			return;

		if (!getPartByLocalCharacter(uiEvent, hitWorld))
		{
			G3D::Ray ray = getSearchRay(uiEvent);
			hitWorld = humanoid->getHead() ? humanoid->getHead()->getCoordinateFrame().translation : ray.origin;
			hitWorld += ray.direction;
		}

		humanoid->setTargetPoint(hitWorld);
	}
}
