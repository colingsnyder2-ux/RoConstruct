// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast
// 005a5710 (369 B) Workspace::verifyCamera (INFERRED name, see Workspace.h): keep currentCamera (+0x3fc) inside this
// workspace, else reuse the first Camera child or clone cameraTemplate (+0x404) under the workspace, then setCamera.
#include "v8datamodel/Workspace.h"
#include "v8datamodel/Camera.h"

namespace RBX
{
	void Workspace::verifyCamera()
	{
		if (currentCamera)
		{
			Instance* parent = currentCamera->getParent();
			if (parent == this || isAncestorOf(parent))
				return;
		}
		boost::shared_ptr<Camera> camera = shared_from(findFirstChildOfType<Camera>());
		if (!camera)
		{
			camera = boost::shared_polymorphic_downcast<Camera>(cameraTemplate->clone()); // exe 005a1680 = shared_polymorphic_downcast<Camera,Instance>
			camera->setParent(this);
		}
		setCamera(camera.get());
	}
}
