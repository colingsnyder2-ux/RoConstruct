// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// Camera verb rows of the StandardVerbs / command-verb unit (00580000..00584000) that only
// native-classes/DocumentInitialize.cpp carries. That file also holds CRobloxDoc (MFC/ATL) code and does not
// compile for the browser, so these rows are copied from it verbatim, as AppUnit580CameraVerbs.cpp does for the
// doIt rows: CameraVerb::CameraVerb, FixedCameraCommand::isChecked / doIt, and the isEnabled slot of each camera
// verb. CRobloxDoc::initializeCommands creates the verbs; BrowserClientEntry.cpp mirrors that step.
#include "StandardVerbs.h"
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/Camera.h"
#include "v8datamodel/Selection.h"
#include "util/Sound.h"

namespace RBX
{
	inline const Name& Verb::getName() const { return name; }
	inline const G3D::Rect2D& RootInstance::getViewPort() { return viewPort; }
	void recordCameraHistory(const char*, const Instance*);
}
#include "NativeCameraCommands.h"

namespace RBX {
CameraVerb::CameraVerb(std::string name, Workspace* ws)
    : Verb(ws, name), workspace(ws), selection(ws) {}
bool FixedCameraCommand::isChecked() const {
    Camera* camera = workspace->getCamera();
    return camera->getCameraType() == Camera::FIXED_CAMERA;
}
void FixedCameraCommand::doIt(IDataState* state) {
    workspace->getCamera()->setCameraType(Camera::FIXED_CAMERA);
    recordCameraHistory(getName().c_str(), workspace);
    state->setDirty(true);
}
bool CameraPanLeftCommand::isEnabled() const { return true; }
bool CameraPanRightCommand::isEnabled() const { return true; }
bool CameraZoomExtentsCommand::isEnabled() const { return true; }
bool CameraTiltUpCommand::isEnabled() const {
    Camera* camera = workspace->getCamera();
    return camera->canTilt(-1);
}
bool CameraTiltDownCommand::isEnabled() const {
    Camera* camera = workspace->getCamera();
    return camera->canTilt(1);
}
bool CameraZoomInCommand::isEnabled() const {
    Camera* camera = workspace->getCamera();
    return camera->canZoom(1);
}
bool CameraZoomOutCommand::isEnabled() const {
    Camera* camera = workspace->getCamera();
    return camera->canZoom(-1);
}
}
