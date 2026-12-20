// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast /DNDEBUG /D_MBCS /I{headers}/variants/boost-explicit-shared-assignment /I{headers}/variants/selection-front-size
// 0057ea40 hand-written: FilteredSelection<PVInstance>::front; overlay header selection-front-size tests size() > 0 (original: sar/jbe, not empty())
#undef _RELEASEASSERT
#include "tool/ToolsArrow.h"
#include "tool/DragTool.h"
#include "v8datamodel/Camera.h"
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/Decal.h"
#include "v8datamodel/Selection.h"
#include "v8datamodel/Workspace.h"
#include <G3D/Rect2D.h>

template RBX::PVInstance * RBX::FilteredSelection<RBX::PVInstance>::front(void);
