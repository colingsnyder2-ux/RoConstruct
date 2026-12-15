// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/_scratch_wnd
// 2008-06 DataModel::renderPass3dAdorn 0057a6c0 (239 B, ret 4) on the real DataModel/Workspace/JointsService headers.
// DataModel members (renderEnabled +0x259, drawId +0x250, forceArrowCursor +0x230, workspace +0x204) come from DataModel.h.
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/JointsService.h"
#include "v8datamodel/MouseCommand.h"

extern "C" void __cdecl fn_00507d20(void* p);                                  // G3D::System::alignedFree
struct Fn0057a6c0Collector { void collect(void* out); };                      // 00578c20 DataModel render-state collector
extern bool g_flag_00974e61;   // INFERRED: debug globals tested by 0057a6c0
extern bool g_flag_00974e62;

struct Fn0057a6c0Array {   // INFERRED: store order in 0057a6c0 is +4,+8,+0,+0xc,+0xd (G3D::Array<Vector4> + two flags)
    void* data; int size; int alloc; bool b0; bool b1;
    Fn0057a6c0Array() { size = 0; alloc = 0; data = 0; b0 = false; b1 = true; }
    ~Fn0057a6c0Array() { fn_00507d20(data); }
    void consume(RBX::Adorn* a);   // 00608890
};

namespace RBX {
void DataModel::renderPass3dAdorn(Adorn* adorn)
{
    if (renderEnabled) {
        ++drawId;
        if (adorn) {
            workspace->render3dAdorn(adorn);
            if (JointsService* joints = find<JointsService>())
                joints->render3dAdornItems(adorn);
            if (!forceArrowCursor)
                workspace->peekMouseCommand()->render3dAdorn(adorn);
            if (g_flag_00974e61 && g_flag_00974e62) {
                Fn0057a6c0Array arr;
                ((Fn0057a6c0Collector*)this)->collect(&arr);
                arr.consume(adorn);
            }
        }
    }
}
}
