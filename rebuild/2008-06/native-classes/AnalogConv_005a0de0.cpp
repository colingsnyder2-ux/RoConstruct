// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL
// 005a0de0 ?joinAllHack@Workspace@RBX@@QAEXXZ: mechanical analog rewrite (analog_convert2.py), byte-proved standalone
#include "v8datamodel/Workspace.h"
#include "v8world/World.h"
void RBX::Workspace::joinAllHack()
{
    world->joinAll();
}
