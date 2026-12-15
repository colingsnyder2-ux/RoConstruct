// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast /D_AFXDLL /DNDEBUG /D_MBCS
// 00641040 AxisMoveTool::render3dAdorn alone (render2d stays in the layout ToolsSurface unit). Exact only with the
// axis-vector-negation profile (codegen analog: Extents() high(-inf()) negates per component into high).
#include "axis-vector-negation/G3D/Vector3.h"
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Workspace.h"
#include "tool/MegaDragger.h"
#include "tool/AxisMoveTool.h"
#include "tool/AxisMoveGrid.h"
#include "v8datamodel/ICameraOwner.h"
#include "util/Extents.h"
#include "AppDraw/DrawAdorn.h"
namespace RBX {
void AxisMoveTool::render3dAdorn(Adorn* adorn) {
    Extents box;
    if (bounds(box)) {
        G3D::CoordinateFrame frame(box.center());
        G3D::Vector3 size = box.size();
        DrawAdorn::handles3d(size, frame, adorn, HANDLE_MOVE,
            workspace->getGCamera().getCoordinateFrame().translation);
    }
}
}
