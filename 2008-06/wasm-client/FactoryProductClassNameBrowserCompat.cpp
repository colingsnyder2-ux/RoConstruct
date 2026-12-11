// Browser-only FactoryProduct / NonFactoryProduct class-name fallbacks.
//
// The recovered unit that carries the remaining `getClassName()` / `className()`
// template specializations (StopgapLuaPush2008.cpp) also contains Lua push
// stopgaps that do not compile against the browser Lua headers, and the
// recovered FilteredSelectionFactory.cpp pulls in MSVC-only std internals.
// Bodies match the recovered 2008 shapes:
//   FactoryProduct<C,D,N>::className()      { return Name::declare<N>(); }
//   FactoryProduct<C,D,N>::getClassName()   { return className(); }
//   NonFactoryProduct<D,N>::getClassName()  { return className(); }
// Only specializations still missing after recovered units link are provided.
#include "util/Name.h"
#include "util/Object.h"

#include "v8tree/Instance.h"
#include "v8tree/Service.h"

namespace RBX { typedef DescendantAdded DescendentAdded; typedef DescendantRemoving DescendentRemoving; }

#include "v8datamodel/RootInstance.h"
#include "v8datamodel/Camera.h"
#include "util/RunStateOwner.h"
#include "v8datamodel/LocalBackpack.h"
#include "v8datamodel/Hopper.h"
#include "gui/Gui.h"
#include "v8datamodel/Mouse.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/JointInstance.h"
#include "v8datamodel/Lighting2008.h"
#include "v8datamodel/FlagStandService.h"
#include "v8datamodel/GeometryService.h"
#include "v8datamodel/PhysicsService.h"
#include "Network/IdSerializer.h"
#include "SoundChannel/SoundChannel.h"

namespace RBX { namespace Network { extern const char sReplicator[]; } }
namespace RBX { class PartInstance; extern char sPart[]; }

namespace RBX
{
	// FactoryProduct<C, D, N>::className / getClassName
	template<> const Name& FactoryProduct<Camera, Instance, sCamera>::className() { return Name::declare(sCamera, -1); }
	template<> const Name& FactoryProduct<Camera, Instance, sCamera>::getClassName() const { return className(); }

	template<> const Name& FactoryProduct<RunService, Instance, sRunService>::className() { return Name::declare(sRunService, -1); }
	template<> const Name& FactoryProduct<RunService, Instance, sRunService>::getClassName() const { return className(); }

	template<> const Name& FactoryProduct<LocalBackpack, RelativePanel, sLocalBackpack>::className() { return Name::declare(sLocalBackpack, -1); }

	template<> const Name& FactoryProduct<StarterPackService, Hopper, sStarterPackService>::className() { return Name::declare(sStarterPackService, -1); }

	template<> const Name& FactoryProduct<Soundscape::SoundService, Instance, Soundscape::sSoundService>::className() { return Name::declare("SoundService", -1); }
	template<> const Name& FactoryProduct<FlagStandService, Instance, sFlagStandService>::className() { return Name::declare(sFlagStandService, -1); }
	template<> const Name& FactoryProduct<GeometryService, Instance, sGeometryService>::className() { return Name::declare(sGeometryService, -1); }
	template<> const Name& FactoryProduct<GeometryService, Instance, sGeometryService>::getClassName() const { return className(); }
	template<> const Name& FactoryProduct<Lighting, Instance, sLighting>::className() { return Name::declare(sLighting, -1); }

	template<> const Name& FactoryProduct<Glue, JointInstance, sGlue>::className() { return Name::declare(sGlue, -1); }
	template<> const Name& FactoryProduct<Motor, JointInstance, sMotor>::className() { return Name::declare(sMotor, -1); }
	template<> const Name& FactoryProduct<Rotate, JointInstance, sRotate>::className() { return Name::declare(sRotate, -1); }
	template<> const Name& FactoryProduct<RotateP, JointInstance, sRotateP>::className() { return Name::declare(sRotateP, -1); }
	template<> const Name& FactoryProduct<RotateV, JointInstance, sRotateV>::className() { return Name::declare(sRotateV, -1); }
	template<> const Name& FactoryProduct<Snap, JointInstance, sSnap>::className() { return Name::declare(sSnap, -1); }
	template<> const Name& FactoryProduct<Weld, JointInstance, sWeld>::className() { return Name::declare(sWeld, -1); }
	template<> const Name& FactoryProduct<PartInstance, PVInstance, sPart>::className() { return Name::declare(sPart, -1); }
	template<> const Name& FactoryProduct<Glue, JointInstance, sGlue>::getClassName() const { return className(); }
	template<> const Name& FactoryProduct<Motor, JointInstance, sMotor>::getClassName() const { return className(); }
	template<> const Name& FactoryProduct<Rotate, JointInstance, sRotate>::getClassName() const { return className(); }
	template<> const Name& FactoryProduct<RotateP, JointInstance, sRotateP>::getClassName() const { return className(); }
	template<> const Name& FactoryProduct<RotateV, JointInstance, sRotateV>::getClassName() const { return className(); }
	template<> const Name& FactoryProduct<Snap, JointInstance, sSnap>::getClassName() const { return className(); }
	template<> const Name& FactoryProduct<Weld, JointInstance, sWeld>::getClassName() const { return className(); }
	template<> const Name& FactoryProduct<PartInstance, PVInstance, sPart>::getClassName() const { return className(); }

	// NonFactoryProduct<D, N>::className / getClassName
	template<> const Name& NonFactoryProduct<Instance, sMouse>::className() { return Name::declare(sMouse, -1); }
	template<> const Name& NonFactoryProduct<Instance, sMouse>::getClassName() const { return className(); }

	template<> const Name& NonFactoryProduct<Instance, sServiceProvider>::className() { return Name::declare(sServiceProvider, -1); }
	template<> const Name& NonFactoryProduct<Instance, sServiceProvider>::getClassName() const { return className(); }

	template<> const Name& NonFactoryProduct<RootInstance, sWorkspace>::className() { return Name::declare(sWorkspace, -1); }
	template<> const Name& NonFactoryProduct<RootInstance, sWorkspace>::getClassName() const { return className(); }
	template<> const Name& NonFactoryProduct<Instance, sPhysicsService>::className() { return Name::declare(sPhysicsService, -1); }
	template<> const Name& NonFactoryProduct<Instance, sPhysicsService>::getClassName() const { return className(); }
	template<> const Name& NonFactoryProduct<Network::IdSerializer, Network::sReplicator>::className() { return Name::declare(Network::sReplicator, -1); }
	template<> const Name& NonFactoryProduct<Network::IdSerializer, Network::sReplicator>::getClassName() const { return className(); }

	// NonFactoryProduct<Instance, nullptr>::className (recovered FilteredSelectionFactory shape)
	template<> const Name& NonFactoryProduct<Instance, static_cast<const char*>(0)>::className() { return Name::declare("FilteredSelection", -1); }
	template<> const Name& NonFactoryProduct<Instance, static_cast<const char*>(0)>::getClassName() const { return className(); }
}

namespace RBX { namespace Soundscape { extern char sSoundService[]; } }
