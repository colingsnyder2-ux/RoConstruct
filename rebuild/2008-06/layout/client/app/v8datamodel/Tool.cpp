// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/Tool.h"
#include "v8datamodel/JointInstance.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/Mouse.h"
#include "humanoid/Humanoid2008.h"
#include "Network/Players.h"
#include "v8datamodel/Backpack.h"
#include "tool/DragUtilities.h"
#include "v8datamodel/ToolMouseCommand.h"
#include "StandardVerbs.h"
#include "tool/DecalTool.h"
#include "reflection/reflection.inl"
#include "v8datamodel/DataModel.h"
#include "LocalBackpack2008/LocalBackpack2008.h"
#include <boost/shared_ptr.hpp>
#include "v8datamodel/PartInstance.h"

namespace RBX
{
	extern Reflection::PropDescriptor<Tool, G3D::CoordinateFrame> prop_Grip;               // 0097b7a8
	extern Reflection::SignalDesc<Tool, void(boost::shared_ptr<Instance>)> event_Equipped; // 0097b758
	extern Reflection::SignalDesc<Tool, void(void)> event_Unequipped;                      // 0097b708
	extern Reflection::SignalDesc<Tool, void(void)> event_Activated;                       // 0097b818
	extern Reflection::SignalDesc<Tool, void(void)> event_Deactivated;                     // 0097b6d4

	// getTorso 005d8b10, findRightArm 005d7a90, findRightShoulder 005d9010; returns 2/3/4/5 (IN_WORKSPACE .. EQUIPPED).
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

	// 005fdaf0 (ISelectable3d this): children loop, __RTDynamicCast to IRenderable, render3dSelect (slot 0x10)
	void Tool::render3dSelect(Adorn* adorn, SelectState selectState)
	{
		for (size_t i = 0; i < numChildren(); i++)
		{
			if (IRenderable* renderable = dynamic_cast<IRenderable*>(getChild(i)))
				renderable->render3dSelect(adorn, selectState);
		}
	}

	// 005fe140: findLocalPlayer 0049ac80, getPlayerBackpack 0048c470, moveAllToolsToBackpack 005fdfe0,
	// setParent 0055a8f0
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

	// 005fe1d0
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

	// onLocalClicked 005fe198): getCharacter (+0x170), findFirstChildOfType<Tool> 005fdf00, getPlayerBackpack
	// 0048c470, setParent 0055a8f0.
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

	// 005b1830): handleTouched +0x204 disconnect 00595230, PartInstance::findParts 0059c640,
	// DragUtilities::unJoinFromOutsiders 0060ec60, modelIsCharacter 005d9a20, getRightArm 005d8f10, getHandle 005b08a0,
	// setCanCollide(false) 0059dd80 (2008 addition), "RightGrip" 0083d5c4, getRightArmGrip 005d7a30, buildWeld 00628fd0.
	void Tool::upTo_Equipped()
	{
		handleTouched.disconnect();

		std::vector<boost::weak_ptr<PartInstance> > parts;
		PartInstance::findParts(this, parts);
		DragUtilities::unJoinFromOutsiders(parts);

		Humanoid* humanoid = Humanoid::modelIsCharacter(getParent());
		PartInstance* arm = humanoid->getRightArm();
		// getHandle 005fd760 is inlined here in the original unit (Tool.cpp defines it out of line in this build):
		// the call goes straight to getHandleConst (folded onto 005b08a0).
		PartInstance* handle = const_cast<PartInstance*>(getHandleConst());
		if (handle)
			handle->setCanCollide(false);

		buildWeld(arm, handle, humanoid->getRightArmGrip(), grip, "RightGrip");
	}

	// 005ff750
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

	// 005ffa10: findServiceProvider 004898d0 (old / new parent), backendProcessing 00495eb0, setDesiredState 005ff900,
	// Instance::onAncestorChanged 0055acc0, rebuildBackendState 005fdb70, findLocalCharacter 0049aca0. The frontend
	// branch for the old provider is setBackendToolStateNoReplicate(NOTHING) inlined.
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

	// 005ffb70: CoordinateFrame != 004765e0, find<Workspace> 00491e50, raiseDrawChanged (Notifier raise 00576940 at
	// Workspace +0x344), raisePropertyChanged 0040db00 (prop_Grip 0097b7a8), IEquipable::weld (Tool +0x1a4) setC1 005e44c0
	// (a JointInstance member in 2008: see v8datamodel/JointInstance.h).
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

	// INFERRED: prop_Grip and the four event_* descriptors have external linkage (ToolEvents.cpp, same original unit, references them by name).
	// Dynamic initializers 007f7640, 007f76a0, 007f7700, 007f7760, 007f77c0, 007f7820, 007f7880, 007f78e0, 007f7910,
	// 007f7930, 007f7960, 007f7990 (in this order). Grip / BackendToolState / ActivationState push STREAMING (4),
	// GripPos / GripForward / GripUp / GripRight push UI (1).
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

	// 005fd3e0: name_name 00975338, findAttribute 0057c2b0, getValue 0057c360, "BackendToolState" 008416e8,
	// "ActivationState" 008416d8, Instance::readProperty 00559170. Reads the public Name::name member directly, as the
	// "guess" in util/Name.h): string pointer in eax and binder in edx where the original has edx / ecx.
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

	void Tool::downFrom_InCharacter()
	{
		characterChildAdded.disconnect();
		characterChildRemoved.disconnect();
	}

	void Tool::downFrom_HasTorso()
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

	void Tool::setBackendToolState(int value)
	{
		if (value != backendToolState)
		{
			setBackendToolStateNoReplicate(value);
			raisePropertyChanged(prop_BackendToolState);
		}
	}

	// computeDesiredState() has no out-of-line copy in the 2008 image: it is inlined into rebuildBackendState 005fdb70
	// (getHandleConst 005b08a0, Workspace::contextInWorkspace 005a33d0, computeDesiredState(Instance*) 005fd460).
	Tool::ToolState Tool::computeDesiredState()
	{
		if (!getHandleConst())
			return NOTHING;

		if (!Workspace::contextInWorkspace(this))
			return HAS_HANDLE;

		return computeDesiredState(getParent());
	}

	// 005fdb70: ServiceProvider::findServiceProvider 004898d0, setDesiredState 005ff900.
	void Tool::rebuildBackendState()
	{
		ToolState desiredState = computeDesiredState();
		setDesiredState(desiredState, ServiceProvider::findServiceProvider(this));
	}

	// 005fdc40: weld +0x1a4 (IEquipable), setDesiredState(HAS_TORSO = 4) 005ff900, rebuildBackendState 005fdb70.
	void Tool::onEvent_RemovedBackend(boost::shared_ptr<Instance> child)
	{
		if (ServiceProvider::findServiceProvider(this) && child.get() != this)
		{
			if (child.get() == weld.get())
				setDesiredState(HAS_TORSO, ServiceProvider::findServiceProvider(this));

			rebuildBackendState();
		}
	}

	// 005fec80: getHandleConst 005b08a0, the Tool slot assign 005febb0 (bind of onEvent_HandleTouched 005fe030),
	// PartInstance::event_Touched 00976164 connect 004a3340 with priority 10, handleTouched +0x204 assignment 00595540,
	// else disconnect 00595230.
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

	// 005ff050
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

	// 005ff1a0: Network::Players::findLocalCharacter 0049aca0, ServiceProvider::find<Workspace> 00491e50 into workspace
	// +0x1ac, new ToolMouseCommand (0x2c bytes, constructor 005fe280) into toolMouseCommand +0x200,
	// Workspace::setMouseCommand 005a1fc0.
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

	// 005ffc50 (prop_GripForward setter, initializer 007f7700): CoordinateFrame copy 00513220, getColumn 00513240,
	// Vector3::unitize(tolerance) 00518470, setColumn 00513260, setGrip 005ffb70. Same statement shape as setGripUp /
	// setGripRight (OgreAuto_RBX_Tool.cpp).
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

	// 00600420: drawSelected inlines as backendToolState >= EQUIPPED (+0x1c4 >= 5).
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

	// 005ff680: toolMouseCommand +0x200 -> the inherited non-virtual ScriptMouseCommand::getMouse 005cf8d0 (direct call
	// 005ff6c7); otherwise Creatable<Instance>::create<Mouse> 005ff600.
	boost::shared_ptr<Mouse> Tool::getMouse()
	{
		boost::shared_ptr<Mouse> mouse;

		if (toolMouseCommand)
			mouse = toolMouseCommand->getMouse();
		else
			mouse = Creatable<Instance>::create<Mouse>();

		return mouse;
	}

	void Tool::activate()
	{
		setFrontendActivationState(frontendActivationState + (frontendActivationState % 2) + 1);
	}

	void Tool::deactivate()
	{
		setFrontendActivationState(frontendActivationState + ((frontendActivationState + 1) % 2) + 1);
	}
}

// 005fdbc0

namespace RBX
{
	void Tool::onEvent_AddedBackend(boost::shared_ptr<Instance> instance)
	{
		if (instance.get() != this)
			rebuildBackendState();
	}

}

// 005fed60

namespace RBX
{
	void Tool::upTo_InCharacter()
	{
		characterChildAdded =
		    Instance::event_childAdded.connect(getParent(), boost::bind(&Tool::onEvent_AddedBackend, this, _1), 10);
		characterChildRemoved =
		    Instance::event_childRemoved.connect(getParent(), boost::bind(&Tool::onEvent_RemovedBackend, this, _1), 10);
	}

}

// 005feed0

namespace RBX
{
	void Tool::upTo_HasTorso()
	{
		Humanoid* humanoid = Humanoid::modelIsCharacter(getParent());
		PartInstance* torso = humanoid->getTorso();

		torsoChildAdded =
		    Instance::event_childAdded.connect(torso, boost::bind(&Tool::onEvent_AddedBackend, this, _1), 10);
		torsoChildRemoved =
		    Instance::event_childRemoved.connect(torso, boost::bind(&Tool::onEvent_RemovedBackend, this, _1), 10);
	}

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
}

// INFERRED: layout and class names guessed from the disassembly.
// The object at +0x108 is a container: +0 iterator-proxy pointer, +0xc first, +0x10 last.
// Elements are 8 bytes (pointer + refcount, shared_ptr style).
// The _invalid_parameter_noinfo calls come from checked-iterator checks (_SECURE_SCL).
extern "C" __declspec(dllimport) void __cdecl _invalid_parameter_noinfo(void);

struct SrcBase
{
	virtual ~SrcBase() {}
};

struct DstType : SrcBase
{
};

struct Elem8
{
	SrcBase* ptr;
	int rc;
};

struct Range8
{
	Range8* cont; // +0: iterator-base container pointer
	int pad[2];
	Elem8* first; // +0xc
	Elem8* last;  // +0x10
};

struct Owner
{
	char pad[0x108];
	Range8* range;
};

extern "C" DstType* __fastcall fn_005fdf00(Owner* self, int unusedEdx)
{
	if (!self->range)
		return 0;

	Range8* r = self->range;
	Elem8* endPtr = r->last;
	if (r->first > endPtr)
		_invalid_parameter_noinfo();
	Range8* endCont = r->cont;

	r = self->range;
	Elem8* cur = r->first;
	if (cur > r->last)
		_invalid_parameter_noinfo();
	Range8* curCont = r->cont;

	for (;;)
	{
		if (!curCont || curCont != endCont)
			_invalid_parameter_noinfo();
		if (cur == endPtr)
			return 0;
		if (!curCont)
			_invalid_parameter_noinfo();
		if (!(cur < curCont->last))
			_invalid_parameter_noinfo();
		DstType* d = dynamic_cast<DstType*>(cur->ptr);
		if (d)
			return d;
		if (!curCont)
			_invalid_parameter_noinfo();
		if (!(cur < curCont->last))
			_invalid_parameter_noinfo();
		++cur;
	}
}

template void RBX::Name::callDoDeclare<RBX::sTool>();

#undef _RELEASEASSERT

namespace RBX
{
	char sDecalTool[] = "DecalTool"; // INFERRED: literal from the RTTI name .?AVDecalTool@RBX@@

	template<>
	struct NativeToolText<DecalTool>
	{
		static const char* get() { return sDecalTool; }
	};

	// 005a1810
	template<>
	const Name& Named<SurfaceTool, sDecalTool>::getName() const
	{
		return NativeToolName<DecalTool>::get();
	}

	// INFERRED: ToolMouseCommand's name is declared through Name::declare<sToolMouseCommand> (Thunk_005fd800 instantiates callDoDeclare for it)
	template<>
	const Name& Named<ScriptMouseCommand, sToolMouseCommand>::getName() const
	{
		return Name::declare<sToolMouseCommand>();
	}
}

namespace RBX
{
template<class Tool, class Base> void TToolVerb<Tool, Base>::doIt(IDataState*)
{
    if (isChecked()) this->dataModel->getWorkspace()->setNullMouseCommand();
    else this->dataModel->getWorkspace()->setMouseCommand(newMouseCommand());
}

#define TOOL_VERBS(M) \
    M(ArrowTool) M(ResizeTool) M(AxisMoveTool) M(FlatTool) M(GlueTool) M(WeldTool) \
    M(StudsTool) M(InletTool) M(HingeTool) M(RightMotorTool) M(LeftMotorTool) \
    M(OscillateMotorTool) M(ModelSetFrontTool) M(ModelSetPrimaryPartTool) M(AnchorTool) \
    M(LockTool) M(FillTool) M(DropperTool) M(NullTool) M(GameTool) M(GrabTool) \
    M(CloneTool) M(HammerTool) M(SlingshotTool) M(RocketTool) M(LaserTool)

#define INSTANTIATE(T) \
    template void TToolVerb<T, RunStateVerb>::doIt(IDataState*);
TOOL_VERBS(INSTANTIATE)
#undef INSTANTIATE
#undef TOOL_VERBS
}

#undef _RELEASEASSERT

namespace RBX
{
	template<class Tool, class Base>
	bool TToolVerb<Tool, Base>::isChecked() const
	{
		MouseCommand* command = dataModel->getWorkspace()->getCurrentMouseCommand();
		if (command)
			return typeid(Tool) == typeid(*command);
		return false;
	}

	template bool TToolVerb<ResizeTool, RunStateVerb>::isChecked() const;
}

#undef _RELEASEASSERT

namespace RBX
{
	template bool TToolVerb<AxisMoveTool, RunStateVerb>::isChecked() const;
}

#undef _RELEASEASSERT

namespace RBX
{
	template bool TToolVerb<AnchorTool, RunStateVerb>::isChecked() const;
	template bool TToolVerb<LockTool, RunStateVerb>::isChecked() const;
}

#undef _RELEASEASSERT

namespace RBX
{
	template bool TToolVerb<RocketTool, RunStateVerb>::isChecked() const;
	template bool TToolVerb<SlingshotTool, RunStateVerb>::isChecked() const;
}

#undef _RELEASEASSERT

namespace RBX
{
	template bool TToolVerb<ArrowTool, RunStateVerb>::isChecked() const;
	template bool TToolVerb<NullTool, RunStateVerb>::isChecked() const;
	template bool TToolVerb<FillTool, RunStateVerb>::isChecked() const;
	template bool TToolVerb<DropperTool, RunStateVerb>::isChecked() const;
	template bool TToolVerb<ModelSetPrimaryPartTool, RunStateVerb>::isChecked() const;
}

#undef _RELEASEASSERT

namespace RBX
{
#define RBX_TOOL_CHECKED(T) template bool TToolVerb<T, RunStateVerb>::isChecked() const;
	RBX_TOOL_CHECKED(GlueTool)
	RBX_TOOL_CHECKED(WeldTool)
	RBX_TOOL_CHECKED(StudsTool)
	RBX_TOOL_CHECKED(InletTool)
	RBX_TOOL_CHECKED(HingeTool)
	RBX_TOOL_CHECKED(RightMotorTool)
	RBX_TOOL_CHECKED(LeftMotorTool)
	RBX_TOOL_CHECKED(OscillateMotorTool)
	RBX_TOOL_CHECKED(ModelSetFrontTool)
#undef RBX_TOOL_CHECKED
}

#undef _RELEASEASSERT

namespace RBX
{
	template bool TToolVerb<CloneTool, RunStateVerb>::isChecked() const;
	template bool TToolVerb<FlatTool, RunStateVerb>::isChecked() const;
	template bool TToolVerb<GameTool, RunStateVerb>::isChecked() const;
	template bool TToolVerb<GrabTool, RunStateVerb>::isChecked() const;
	template bool TToolVerb<HammerTool, RunStateVerb>::isChecked() const;
	template bool TToolVerb<LaserTool, RunStateVerb>::isChecked() const;
}

struct CountBase
{
	virtual void dispose() = 0;
	virtual void destroy() = 0;
	long use_count_;
	long weak_count_;

	void weak_release()
	{
		if (_InterlockedDecrement(&weak_count_) == 0)
			destroy();
	}

	void release()
	{
		if (_InterlockedDecrement(&use_count_) == 0)
		{
			dispose();
			weak_release();
		}
	}
};

struct SharedCount
{
	CountBase* pi;

	SharedCount() : pi(0) {}

	~SharedCount()
	{
		if (pi)
			pi->release();
	}
};

struct SharedPartPtr
{
	void* px;
	SharedCount pn;
};

struct PartInstance;

struct PartHolder
{
	char pad0[0x1a0];
	void* part;
	SharedCount partCount;
};

struct PartArg
{
	char pad0[0x148];
	PartInstance* part;
};

extern "C" SharedPartPtr* fn_00618a40(SharedPartPtr* ret, PartInstance* p) throw(...);

namespace RBX
{
	extern void fn_00642fc0();
}

namespace RBX
{
	void Tool::sub_005fd3d0()
	{
		fn_00642fc0();
	}
}

namespace RBX
{
	void LocalBackpack::cycleUp() {}
}

namespace RBX
{
	void LocalBackpack::cycleDown() {}
}

extern "C" long _InterlockedDecrement(long volatile*);
#pragma intrinsic(_InterlockedDecrement)

// INFERRED: minimal local boost::shared_ptr layout; real headers not shown.

// INFERRED: callees may throw, so the temp gets an EH frame (extern "C" is nothrow under /EHsc otherwise).

extern "C" void __fastcall fn_005fbff0(PartHolder* self, int unusedEdx, PartArg* arg)
{
	SharedPartPtr tmp;
	SharedPartPtr* r = fn_00618a40(&tmp, arg->part);
	self->part = r->px;
	((boost::detail::shared_count*)(&self->partCount))->operator=(*(const boost::detail::shared_count*)(&r->pn));
}

namespace RBX
{
	// 005fd3d0: single-instruction tail call. INFERRED: fn_00642fc0 is the unresolved target of the
	// original 5-byte jmp; the name is not in the identity registry, so the member is kept as sub_005fd3d0.

	// 0097b7e0
	extern "C"
	{
	extern Reflection::PropDescriptor<Tool, int> prop_BackendToolState;
	}

	// inline empty stand-ins reproduce the inlined-to-nothing switch cases and the original 7/6-entry
	// jump tables without redefining Tool members from the separate Tool.cpp unit.
	namespace
	{
		inline void emptyUpToWorkspace() {}

		inline void emptyUpToActivated() {}

		inline void emptyDownFromWorkspace() {}
	}

	// 005ff900: walk backendToolState one step at a time toward the desired state.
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

			// inlined setBackendToolState(next)
			if (next != (int)backendToolState)
			{
				setBackendToolStateNoReplicate(next);
				raisePropertyChanged(prop_BackendToolState);
			}
		} while ((int)desiredState != (int)backendToolState);
	}

}

#pragma float_control(precise, on, push)
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
struct Item
{
	void consume(void* product);
};

struct Source
{
	Item* next();
};

extern void* __cdecl func_005a3380(Source* source);

void __cdecl func_005fdfa0(Source* source)
{
	void* product = func_005a3380(source);
	if (product)
	{
		Item* item = source->next();
		while (item)
		{
			item->consume(product);
			item = source->next();
		}
	}
}

#pragma float_control(pop)

namespace RBX
{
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

	MouseCommand* ToolMouseCommand::onMouseDown(const UIEvent& uiEvent)
	{
		updateTargetPoint(uiEvent);
		tool->activate();
		return ScriptMouseCommand::onMouseDown(uiEvent);
	}

	MouseCommand* ToolMouseCommand::onMouseUp(const UIEvent& uiEvent)
	{
		updateTargetPoint(uiEvent);
		tool->deactivate();
		return ScriptMouseCommand::onMouseUp(uiEvent);
	}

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
