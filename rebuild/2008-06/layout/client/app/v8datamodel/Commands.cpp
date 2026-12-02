// =============================================================================
// Commands.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/Commands.cpp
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

// ??1StandardVerbs@RBX@@QAE@XZ (StandardVerbs::~StandardVerbs) converted from the exact server analog src/2008-06/00450450.cpp; byte-exact vs 2008.
#include "StandardVerbs.h"

RBX::StandardVerbs::~StandardVerbs()
{
}

// 2008-06 native camera verb bodies and the VerbContainer-taking EditSelectionVerb / DeleteBase constructors of the
// StandardVerbs / command verbs translation unit (0057d250..005831ff) inside the application range 00580000..00584000,
// inactive. Verified by tests/record_native_app_unit580.py. Every header is a committed native header, read-only here
// (StandardVerbs.h, NativeCameraCommands.h, v8datamodel/Workspace.h, Selection.h, util/Sound.h).
//
// The bodies are the ones the committed native-classes/DocumentInitialize.cpp carries next to CRobloxDoc code
// (maintainer exclusion: that file is not compiled here); this unit holds only the verb rows:
//   * EditSelectionVerb(VerbContainer*, std::string, DataModel*) 00580b50, DeleteBase(VerbContainer*, DataModel*,
//     std::string) 00581010;
//   * CameraVerb::doIt 005819a0 (SoundService STEP_SOUND, setDirty), CameraPanLeft / PanRight / TiltUp / TiltDown /
//     ZoomIn / ZoomOut / ModelView doIt 005819d0..00581bc0 (vtable slot 4 of each camera verb vtable);
//   * CameraCenterCommand::isEnabled 00582300 (slot 2).
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/Selection.h"
#include "util/Sound.h"

namespace RBX
{
	inline const G3D::Rect2D& RootInstance::getViewPort() { return viewPort; }
}
#include "NativeCameraCommands.h"

namespace RBX
{
	void CameraVerb::doIt(IDataState* state)
	{
		ServiceProvider::create<Soundscape::SoundService>(static_cast<Instance*>(workspace))->playSound(STEP_SOUND);
		state->setDirty(true);
	}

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

	void CameraTiltUpCommand::doIt(IDataState* state)
	{
		Camera* camera = workspace->getCamera();
		if (camera->tiltUnits(-1))
			CameraVerb::doIt(state);
	}

	void CameraTiltDownCommand::doIt(IDataState* state)
	{
		Camera* camera = workspace->getCamera();
		if (camera->tiltUnits(1))
			CameraVerb::doIt(state);
	}

	void CameraZoomInCommand::doIt(IDataState* state)
	{
		Camera* camera = workspace->getCamera();
		if (camera->zoom(1.0f))
			CameraVerb::doIt(state);
	}

	void CameraZoomOutCommand::doIt(IDataState* state)
	{
		Camera* camera = workspace->getCamera();
		if (camera->zoom(-1.0f))
			CameraVerb::doIt(state);
	}

	void CameraModelViewCommand::doIt(IDataState* state)
	{
		workspace->setImageServerView(workspace->getViewPort());
		CameraVerb::doIt(state);
	}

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

	template<> boost::shared_ptr<Workspace> shared_from<Workspace>(Workspace*);

	EditSelectionVerb::EditSelectionVerb(VerbContainer* container, std::string name, DataModel* dm)
		: Verb(container, name), workspace(shared_from(dm ? dm->create<Workspace>() : NULL)), selection(dm), dataModel(dm)
	{
	}

	DeleteBase::DeleteBase(VerbContainer* container, DataModel* dm, std::string name)
		: EditSelectionVerb(container, name, dm), rewardHopper(false)
	{
	}
}

// Native StatsCommand methods: 0057d9f0, 0057db00, 0057db90.
#include "gui/Gui.h"

namespace RBX {
void StatsCommand::doIt(IDataState*) {
    GuiRoot* root = dataModel->getGuiRoot();
    TopMenuBar* first = dynamic_cast<TopMenuBar*>(root->findFirstChildByName("StatsHud1"));
    if (first) first->setVisible(!first->isVisible());
    TopMenuBar* second = dynamic_cast<TopMenuBar*>(root->findFirstChildByName("StatsHud2"));
    if (second) second->setVisible(!second->isVisible());
}

bool StatsCommand::isEnabled() const {
    GuiRoot* root = dataModel->getGuiRoot();
    return dynamic_cast<TopMenuBar*>(root->findFirstChildByName("StatsHud1")) != 0;
}

bool StatsCommand::isChecked() const {
    GuiRoot* root = dataModel->getGuiRoot();
    const TopMenuBar* menu = dynamic_cast<TopMenuBar*>(root->findFirstChildByName("StatsHud1"));
    return menu && menu->isVisible();
}
}

// 2008-06 native RunStateVerb / EditSelectionVerb destructors (0057dfd0, 0057e050), split out of Verb.cpp.
// They sit beside RunStateVerb's constructor (0057e330) and the stats verbs (0057d9f0..0057db90, Commands.cpp), far
// from Verb::~Verb (005832c0, v8tree/Verb.cpp). Each calls ~Verb out of line; in a unit that also defines ~Verb MSVC
// inlines it in every definition order, so they were compiled in a separate original file.
#include "v8tree/Verb.h"

RBX::RunStateVerb::~RunStateVerb() {}
RBX::EditSelectionVerb::~EditSelectionVerb() {}

#include "util/Math.h"

namespace RBX {
RotateAxisCommand::RotateAxisCommand(std::string name, DataModel* model) : EditSelectionVerb(name, model) {}
ControllerCommand::ControllerCommand(std::string name, DataModel* model) : EditSelectionVerb(name, model) {}
RotateSelectionVerb::RotateSelectionVerb(DataModel* model) : RotateAxisCommand("SelectionRotate", model) {}
TiltSelectionVerb::TiltSelectionVerb(DataModel* model) : RotateAxisCommand("SelectionTilt", model) {}
PrimaryControllerCommand::PrimaryControllerCommand(DataModel* model) : ControllerCommand("Controller1", model) {}
SecondaryControllerCommand::SecondaryControllerCommand(DataModel* model) : ControllerCommand("Controller2", model) {}
G3D::Matrix3 RotateSelectionVerb::getRotationAxis() { return Math::matrixRotateY(); }
}

namespace RBX {

FirstPersonCommand::FirstPersonCommand(DataModel* model) : Verb(model, "FirstPersonIndicator"), dataModel(model) {}
StatsCommand::StatsCommand(DataModel* model) : Verb(model, "Stats"), dataModel(model) {}
EngineStatsCommand::EngineStatsCommand(DataModel* model) : Verb(model, "EngineStats"), dataModel(model) {}
JoinCommand::JoinCommand(DataModel* model) : Verb(model, "JoinCommand"), dataModel(model) {}
ClearStarterpack::ClearStarterpack(DataModel* model) : Verb(model, "ClearStarterpack"), dataModel(model) {}
ClearBackpack::ClearBackpack(DataModel* model) : Verb(model, "ClearBackpack"), dataModel(model) {}
ForceAssertionCommand::ForceAssertionCommand(DataModel* model) : Verb(model, "ForceAssertion") {}
DeleteBase::DeleteBase(DataModel* model, std::string name, bool reward) : EditSelectionVerb(name, model), rewardHopper(reward) {}
inline MoveUpSelectionVerb::MoveUpSelectionVerb(DataModel* dm, const std::string& name, float height)
    : EditSelectionVerb(name, dm), moveUpHeight(height) {}
MoveUpPlateVerb::MoveUpPlateVerb(DataModel* dm)
    : MoveUpSelectionVerb(dm, "SelectionUpPlate", 0.4f)
{
}
MoveUpBrickVerb::MoveUpBrickVerb(DataModel* dm) : MoveUpSelectionVerb(dm, "SelectionUpBrick", 1.2f) {}

}

#include "v8datamodel/PVInstance.h"

namespace RBX {
static __declspec(noinline) bool controllable(PVInstance* item)
{
    return item->isControllable();
}

bool ControllerCommand::isEnabled() const
{
    if (!(selection->size() > 0)) return false;
    FilteredSelection<PVInstance>* items = ServiceProvider::create<FilteredSelection<PVInstance> >(
        static_cast<const ServiceProvider*>(dataModel));
    return items->findFirst(controllable) != NULL;
}
}

#include "util/RunStateOwner.h"
#include "v8datamodel/ModelInstance.h"
#include "Network/Players.h"
#include "v8xml/SerializerV2.h"
#include <stdexcept>
#include <boost/bind.hpp>

void __cdecl collectSelection(XmlElement*, boost::shared_ptr<RBX::Instance>);

namespace RBX {

inline const Name& Verb::getName() const { return name; }
void recordCameraHistory(const char*, const Instance*);

namespace Network {
class Client { public: static bool clientIsPresent(const Instance*, bool); };
class Server { public: static bool serverIsPresent(const Instance*, bool); };
}

static __declspec(noinline) void checkRunPermissions(Instance* instance) {
    if (Network::Client::clientIsPresent(instance, true) && !Network::Server::serverIsPresent(instance, true)) {
        std::string message("Insufficinet permissions");
        throw std::runtime_error(message);
    }
}

void DuplicateSelectionVerb::doIt(IDataState* state) {
    checkRunPermissions(dataModel);
    std::auto_ptr<XmlElement> root(SerializerV2::newRootElement());
    ServiceProvider::create<Selection>(static_cast<const ServiceProvider*>(dataModel));
    std::for_each(selection->selection->begin(), selection->selection->end(), boost::bind(collectSelection, root.get(), _1));
    SerializerV2::isolateHandles(root.get());
    std::vector<boost::shared_ptr<Instance> > instances;
    workspace->insertItems(root.get(), instances, INSERT_TO_3D_VIEW, ALLOW_PROMPTS);
    selection->setSelection(instances.begin(), instances.end());
    ServiceProvider::create<Soundscape::SoundService>(static_cast<const ServiceProvider*>(dataModel))->playSound(PING_SOUND);
    recordCameraHistory(getName().c_str(), dataModel);
    state->setDirty(true);
}

}

namespace RBX {
template<> boost::shared_ptr<Workspace> shared_from<Workspace>(Workspace*);

EditSelectionVerb::EditSelectionVerb(std::string name, DataModel* model)
    : Verb(model, name), workspace(shared_from(model->getWorkspace())), selection(model), dataModel(model) {}
}

namespace RBX {

class MotorFeature {
public:
    static bool canJoin(Instance*, Instance*);
    static void join(Instance*, Instance*);
};

bool JoinCommand::isEnabled() const
{
    Selection* selection = ServiceProvider::create<Selection>(static_cast<const ServiceProvider*>(dataModel));
    if (selection->size() == 2) {
        boost::shared_ptr<Instance> first = selection->front();
        boost::shared_ptr<Instance> last = selection->back();
        if (MotorFeature::canJoin(first.get(), last.get())) return true;
    }
    return false;
}

void JoinCommand::doIt(IDataState*)
{
    checkRunPermissions(dataModel);
    Selection* selection = ServiceProvider::create<Selection>(static_cast<const ServiceProvider*>(dataModel));
    if (selection->size() == 2) {
        boost::shared_ptr<Instance> first = selection->front();
        boost::shared_ptr<Instance> last = selection->back();
        MotorFeature::join(first.get(), last.get());
    }
}

}

#include "v8datamodel/PartInstance.h"

namespace RBX {

void SelectAllCommand::doIt(IDataState*) {
    checkRunPermissions(dataModel);
    dataModel->getWorkspace()->selectAll();
}

void AllCanSelectCommand::doIt(IDataState* state) {
    checkRunPermissions(dataModel);
    Workspace* workspace = dataModel->getWorkspace();
    PartInstance::setLocked(workspace, false);
    recordCameraHistory(getName().c_str(), workspace);
    state->setDirty(true);
}

bool RunCommand::isEnabled() const {
    RunState state = runService->getRunState();
    return !Network::Client::clientIsPresent(dataModel, true) && state != RS_RUNNING;
}

bool ResetCommand::isEnabled() const {
    RunState state = runService->getRunState();
    return (state == RS_RUNNING || state == RS_PAUSED) && !Network::Players::findLocalPlayer(dataModel);
}

bool StopCommand::isEnabled() const {
    return runService->getRunState() == RS_RUNNING;
}

bool FirstPersonCommand::isEnabled() const {
    return dataModel->getWorkspace()->getCamera()->isFirstPersonCamera();
}

void RunCommand::doIt(IDataState*) {
    checkRunPermissions(dataModel);
    RunService* service = runService.operator->();
    service->setRunState(RS_RUNNING);
}

void StopCommand::doIt(IDataState*) {
    checkRunPermissions(dataModel);
    RunService* service = runService.operator->();
    service->setRunState(RS_PAUSED);
}

void ResetCommand::doIt(IDataState*) {
    checkRunPermissions(dataModel);
    RunService* service = runService.operator->();
    service->setRunState(RS_NORMAL);
}

}

namespace RBX {
RunStateVerb::RunStateVerb(std::string name, DataModel* model)
    : Verb(model, name), dataModel(model), runService(model) {}
}

namespace RBX {

BoolPropertyVerb::BoolPropertyVerb(const std::string& name, DataModel* model, const char* property)
    : EditSelectionVerb(name, model), propertyName(Name::declare(property, -1)) {}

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

}

namespace RBX {

void AttachCameraCommand::doIt(IDataState* state) {
    PVInstance* subject = ServiceProvider::create<FilteredSelection<PVInstance> >(static_cast<const ServiceProvider*>(dataModel))->front();
    workspace->getCamera()->setCameraType(Camera::ATTACH_CAMERA);
    workspace->getCamera()->setCameraSubject(subject);
    recordCameraHistory(getName().c_str(), workspace.get());
    state->setDirty(true);
}

void WatchCameraCommand::doIt(IDataState* state) {
    PVInstance* subject = ServiceProvider::create<FilteredSelection<PVInstance> >(static_cast<const ServiceProvider*>(dataModel))->front();
    workspace->getCamera()->setCameraType(Camera::WATCH_CAMERA);
    workspace->getCamera()->setCameraSubject(subject);
    recordCameraHistory(getName().c_str(), workspace.get());
    state->setDirty(true);
}

void TrackCameraCommand::doIt(IDataState* state) {
    PVInstance* subject = dynamic_cast<PVInstance*>(ServiceProvider::create<Selection>(static_cast<const ServiceProvider*>(dataModel))->front().get());
    if (subject) { workspace->getCamera()->setCameraSubject(subject); workspace->getCamera()->setCameraType(Camera::TRACK_CAMERA); }
    recordCameraHistory(getName().c_str(), workspace.get()); state->setDirty(true);
}

void FollowCameraCommand::doIt(IDataState* state) {
    PVInstance* subject = ServiceProvider::create<FilteredSelection<PVInstance> >(static_cast<const ServiceProvider*>(dataModel))->front();
    workspace->getCamera()->setCameraType(Camera::FOLLOW_CAMERA);
    workspace->getCamera()->setCameraSubject(subject);
    recordCameraHistory(getName().c_str(), workspace.get()); state->setDirty(true);
}

bool WeldSelectionVerb::isEnabled() const { if (!(selection->size() > 0)) return false; Selection* selected = ServiceProvider::create<Selection>(static_cast<const ServiceProvider*>(dataModel)); return selected->size() > 0; }
bool SnapSelectionVerb::isEnabled() const { if (!(selection->size() > 0)) return false; Selection* selected = ServiceProvider::create<Selection>(static_cast<const ServiceProvider*>(dataModel)); return selected->size() > 0; }
bool DuplicateSelectionVerb::isEnabled() const { Selection* selected = ServiceProvider::create<Selection>(static_cast<const ServiceProvider*>(dataModel)); return selected->size() > 0; }
bool GroupSelectionVerb::isEnabled() const { if (!(selection->size() > 0)) return false; bool ok; { ServiceClient<Selection> temporary(dataModel); ok = temporary->size() > 1; } return ok; }

static __declspec(noinline) bool hasChildren(ModelInstance* model) { return model->numChildren() > 0; }
bool UngroupSelectionVerb::isEnabled() const {
    if (!(selection->size() > 0)) return false;
    FilteredSelection<ModelInstance>* selected = ServiceProvider::create<FilteredSelection<ModelInstance> >(static_cast<const ServiceProvider*>(dataModel));
    return selected->findFirst(hasChildren) != 0;
}

bool AttachCameraCommand::isEnabled() const {
    if (!(selection->size() > 0)) return false;
    bool ok;
    { ServiceClient<FilteredSelection<PVInstance> > temporary(dataModel); ok = temporary->size() == 1; }
    if (ok) return true;
    return false;
}
bool TrackCameraCommand::isEnabled() const {
    if (!(selection->size() > 0)) return false;
    Selection* selected = ServiceProvider::create<Selection>(static_cast<const ServiceProvider*>(dataModel));
    return selected->size() == 1;
}
bool FollowCameraCommand::isEnabled() const {
    if (!(selection->size() > 0)) return false;
    FilteredSelection<PVInstance>* selected = ServiceProvider::create<FilteredSelection<PVInstance> >(static_cast<const ServiceProvider*>(dataModel));
    bool result = selected->size() == 1;
    return result;
}
bool WatchCameraCommand::isEnabled() const {
    if (!(selection->size() > 0)) return false;
    FilteredSelection<PVInstance>* selected = ServiceProvider::create<FilteredSelection<PVInstance> >(static_cast<const ServiceProvider*>(dataModel));
    bool result = selected->size() == 1;
    return result;
}

bool AttachCameraCommand::isChecked() const { Camera* camera = workspace->getCamera(); return camera->getCameraType() == Camera::ATTACH_CAMERA; }
bool TrackCameraCommand::isChecked() const { Camera* camera = workspace->getCamera(); return camera->getCameraType() == Camera::TRACK_CAMERA; }
bool FollowCameraCommand::isChecked() const { Camera* camera = workspace->getCamera(); return camera->getCameraType() == Camera::FOLLOW_CAMERA; }
bool WatchCameraCommand::isChecked() const { Camera* camera = workspace->getCamera(); return camera->getCameraType() == Camera::WATCH_CAMERA; }

void DeleteBase::doIt(IDataState* state) {
    checkRunPermissions(dataModel);
    Selection* current = ServiceProvider::create<Selection>(static_cast<const ServiceProvider*>(dataModel));
    if (current->size() > 0) {
        typedef std::vector<boost::shared_ptr<Instance> > Instances;
        boost::shared_ptr<const Instances> list = current->selection.read();
        if (list) for (Instances::const_iterator i = list->begin(); i != list->end(); ++i) {
            boost::shared_ptr<Instance> child = *i;
            if (!dynamic_cast<Workspace*>(child.get()) && !dynamic_cast<Network::Players*>(child.get())) child->setParent(NULL);
        }
        Soundscape::SoundService* sound = ServiceProvider::create<Soundscape::SoundService>(static_cast<const ServiceProvider*>(dataModel));
        sound->playSound(PAGE_SOUND);
        recordCameraHistory(getName().c_str(), workspace.get());
        state->setDirty(true);
    }
}

void __cdecl cannotSelect(boost::shared_ptr<Instance> instance) {
    PartInstance::setLocked(instance.get(), true);
}

void CanNotSelectCommand::doIt(IDataState* state) {
    checkRunPermissions(dataModel);
    FilteredSelection<PVInstance>* current = ServiceProvider::create<FilteredSelection<PVInstance> >(static_cast<const ServiceProvider*>(dataModel));
    std::for_each(selection->selection->begin(), selection->selection->end(), cannotSelect);
    current->rootSelection->clearSelection();
    recordCameraHistory(getName().c_str(), workspace.get());
    state->setDirty(true);
}

}

#include "v8datamodel/ICameraOwner.h"

namespace RBX {
G3D::Matrix3 TiltSelectionVerb::getRotationAxis()
{
    return Math::matrixTiltQuadrant(Math::toYAxisQuadrant(workspace->getGCamera().getCoordinateFrame()));
}
}

bool RBX::Verb::isEnabled() const { return true; }
bool RBX::Verb::isChecked() const { return false; }
bool RBX::EditSelectionVerb::isEnabled() const { return selection->size() > 0; }

namespace RBX {

bool __cdecl testBooleanProperty(const Name* name, boost::shared_ptr<Instance> item) {
    Reflection::PropertyIterator iter = item->findProperty(*name);
    if (iter != item->properties_end() && dynamic_cast<const Reflection::TypedPropertyDescriptor<bool>*>(&iter.getDescriptor()))
        if ((*iter).getValue<bool>()) return true;
    return false;
}

struct SetBooleanProperty {
    const Name* name;
    bool value;
    SetBooleanProperty(const Name* n, bool v) : name(n), value(v) {}
    void operator()(boost::shared_ptr<Instance>) const;
};

void SetBooleanProperty::operator()(boost::shared_ptr<Instance> item) const {
    Reflection::PropertyIterator iter = item->findProperty(*name);
    if (iter != item->properties_end() && dynamic_cast<const Reflection::TypedPropertyDescriptor<bool>*>(&iter.getDescriptor()))
        if ((*iter).getValue<bool>() != value) (*iter).setValue<bool>(value);
}

void BoolPropertyVerb::doIt(IDataState* state) {
    checkRunPermissions(dataModel);
    bool value = !isChecked();
    std::for_each(selection->selection->begin(), selection->selection->end(), SetBooleanProperty(&propertyName, value));
    recordCameraHistory(propertyName.c_str(), dataModel);
    state->setDirty(true);
}

bool BoolPropertyVerb::isChecked() const {
    return std::find_if(selection->selection->begin(), selection->selection->end(), boost::bind(testBooleanProperty, &propertyName, _1)) != selection->selection->end();
}

}

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class boost::_bi::value<RBX::Name const *>;

namespace RBX {
void CameraCenterCommand::doIt(IDataState* state) {
    ServiceClient<FilteredSelection<PVInstance> > selection(workspace);
    G3D::Vector3 center;
    if (selection->size() >= 1) {
        const std::vector<PVInstance*>& items = selection->items();
        Extents extents = items[0]->getExtentsWorld();
        for (size_t i = 1; i < items.size(); ++i) extents.unionWith(items[i]->getExtentsWorld());
        center = extents.center();
    } else center = G3D::Vector3::zero();
    workspace->getCamera()->setCameraType(Camera::FIXED_CAMERA);
    workspace->getCamera()->setCameraFocus(G3D::CoordinateFrame(center));
    ServiceProvider::create<Soundscape::SoundService>(static_cast<Instance*>(workspace))->playSound(STEP_SOUND);
    state->setDirty(true);
    state->setDirty(true);
}
}

namespace RBX {
void recordCameraHistory(const char*, const Instance*);

void CameraZoomExtentsCommand::doIt(IDataState* state) {
    ServiceClient<FilteredSelection<PVInstance> > selection(workspace);
    Extents extents;
    if (selection->size() >= 1) {
        const std::vector<PVInstance*>& items = selection->items();
        extents = items[0]->getExtentsWorld();
        for (size_t i = 1; i < items.size(); ++i) extents.unionWith(items[i]->getExtentsWorld());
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
}
