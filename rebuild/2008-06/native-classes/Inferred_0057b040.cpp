// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /I{headers} /I{headers}/../../../tools/rbxgs/Client/App/include
// 0057b040: real name from the identity registry; body byte-proved against the native headers (named lane)
#include "v8datamodel/DataModel.h"
#include "util/Name.h"

namespace RBX {

void __thiscall DataModel::onDescendentAdded(Instance* instance)
{
	ServiceProvider::onDescendentAdded(instance);
	setDirty(true);
}

}
