// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast
// NOT BYTE-EXACT: 370 B vs 369 B. Original calls the shared_ptr<Instance> -> shared_ptr<Camera> cast out of line (005a1680, cdecl
// (out, const shared_ptr<Instance>&), no EH state store before it); the inline dynamic_pointer_cast here adds one EH state byte store.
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
			boost::shared_ptr<Camera> c2 = boost::dynamic_pointer_cast<Camera>(cameraTemplate->clone());
			camera = c2;
			camera->setParent(this);
		}
		setCamera(camera.get());
	}
}
