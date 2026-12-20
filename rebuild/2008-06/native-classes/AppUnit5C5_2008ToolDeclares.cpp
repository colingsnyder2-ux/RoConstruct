// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/variants/mfc-noinline-pcxstr /I{headers}/variants/std-noinline-string
// Inactive native rows of the 2008-06 NativeToolName<Tool>::doDeclare instances (StandardVerbs.h, read-only): 101-byte
// static const Name& n = Name::declare(NativeToolText<Tool>::get(), -1) behind call_once. Tool name literals come from the
// committed NativeToolText specializations in StandardVerbs.h (codegen analogs of the 005c5xxx/005a0390 rows).
#include "StandardVerbs.h"

namespace RBX {
template const Name& NativeToolName<ArrowTool>::doDeclare();
template const Name& NativeToolName<ResizeTool>::doDeclare();
template const Name& NativeToolName<FlatTool>::doDeclare();
template const Name& NativeToolName<GlueTool>::doDeclare();
template const Name& NativeToolName<WeldTool>::doDeclare();
template const Name& NativeToolName<StudsTool>::doDeclare();
template const Name& NativeToolName<InletTool>::doDeclare();
template const Name& NativeToolName<HingeTool>::doDeclare();
template const Name& NativeToolName<RightMotorTool>::doDeclare();
template const Name& NativeToolName<LeftMotorTool>::doDeclare();
template const Name& NativeToolName<OscillateMotorTool>::doDeclare();
template const Name& NativeToolName<ModelSetFrontTool>::doDeclare();
template const Name& NativeToolName<ModelSetPrimaryPartTool>::doDeclare();
template const Name& NativeToolName<AnchorTool>::doDeclare();
template const Name& NativeToolName<LockTool>::doDeclare();
template const Name& NativeToolName<FillTool>::doDeclare();
template const Name& NativeToolName<DropperTool>::doDeclare();
template const Name& NativeToolName<NullTool>::doDeclare();
template const Name& NativeToolName<GameTool>::doDeclare();
template const Name& NativeToolName<GrabTool>::doDeclare();
template const Name& NativeToolName<CloneTool>::doDeclare();
template const Name& NativeToolName<HammerTool>::doDeclare();
template const Name& NativeToolName<SlingshotTool>::doDeclare();
template const Name& NativeToolName<RocketTool>::doDeclare();
} // namespace RBX
