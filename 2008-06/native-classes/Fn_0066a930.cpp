// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS /fp:fast
// 0066a930 RBX::GroupDragTool::onMouseUp hand-written unit (R3 manual, body from AppUnit660_2008GroupDragTool.cpp).
#include "tool/GroupDragTool.h"
#include "v8datamodel/Workspace.h"
#include "util/Math.h"
#include "tool/Dragger.h"
#include "StandardVerbs.h"
namespace RBX {
void recordCameraHistory(const char*, const Instance*);
MouseCommand* GroupDragTool::onMouseUp(const UIEvent&) {
    if (dragging) {
        megaDragger->finishDragging();
        dragging = false;
        recordCameraHistory(getName().c_str(), workspace);
    }
    releaseCapture();
    return NULL;
}
}
