// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /I{headers} /I{headers}/../../../tools/rbxgs/Client/App/include
// 005756e0: real name from the identity registry; body byte-proved against the native headers (named lane)
#include "GuiHud2008/GuiBuilder2008.h"
#include "RbxGraphics/Adorn.h"
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Workspace.h"
#include "util/Name.h"

namespace RBX {

void DataModel::buildGui(Adorn* adorn)
{
	GuiBuilder builder;
	builder.buildGui(adorn, this, workspace.get());
}

}
