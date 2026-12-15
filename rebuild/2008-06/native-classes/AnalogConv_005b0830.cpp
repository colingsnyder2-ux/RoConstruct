// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL
// 005b0830 ?getAttachmentPoint@Accoutrement@RBX@@QBEABVCoordinateFrame@G3D@@XZ: mechanical analog rewrite (analog_convert2.py), byte-proved standalone
#include "v8datamodel/Accoutrement.h"
#include "../native-headers/v8datamodel/Workspace.h"

G3D::CoordinateFrame const & RBX::Accoutrement::getAttachmentPoint() const
{
    return attachmentPoint;
}

namespace RBX {
void Accoutrement::downFrom_InCharacter()
{
	characterChildAdded.disconnect();
	characterChildRemoved.disconnect();
}
}

namespace RBX {
void Accoutrement::dropAllOthers(ModelInstance* model, Accoutrement* accoutrement)
{
	Workspace* workspace = Workspace::findWorkspace(model);
	if (workspace)
	{
		Accoutrement* item = model->findFirstChildOfType<Accoutrement>();
		if (item)
		{
			do
			{
				if (item != accoutrement)
					item->setParent(workspace);
				item = model->findFirstChildOfType<Accoutrement>();
			} while (item);
		}
	}
}
}

