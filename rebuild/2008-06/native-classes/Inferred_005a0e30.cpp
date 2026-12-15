// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /I{headers} /I{headers}/../../../tools/rbxgs/Client/App/include
// INFERRED: RBX::Workspace::sub_005a0e30 (placeholder name for 005a0e30 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "v8datamodel/Workspace.h"
#include "v8world/World.h"

void RBX::Workspace::sub_005a0e30()
{
    world->update();
}
