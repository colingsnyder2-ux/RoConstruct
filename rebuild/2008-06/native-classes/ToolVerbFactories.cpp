// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/mfc-noinline-pcxstr /I{headers}/std-noinline-string
// The 2008 client was built without RBXASSERT: getCurrentMouseCommand inlines to a plain load.
#undef _RELEASEASSERT
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Workspace.h"
#include "tool/ToolsArrow.h"
#include "StandardVerbs.h"
#include "tool/AxisMoveTool.h"
#include "tool/BasicMouseTools.h"
#include "tool/FlatTool.h"
#include "tool/SurfaceTools.h"
#include "tool/ModelTools.h"
#include <typeinfo>
#include "tool/NullTool.h"
#include "v8datamodel/ToolsPart.h"
#include "tool/ResizeTool.h"
#include "tool/ShootTools.h"
#include "tool/GroupDragTool.h"
#include "v8datamodel/PartInstance.h"
#include "tool/PartDragTool.h"
namespace RBX {
// from tests/NativeArrowFactoryTrial.cpp
template<> MouseCommand* TToolVerb<ArrowTool,RunStateVerb>::newMouseCommand() {
    return new ArrowTool(this->dataModel->getWorkspace());
}
// from tests/NativeAxisMoveToolMethodsTrial.cpp
// dedup: RBX::TToolVerb<class RBX::AxisMoveTool,class RBX::RunStateVerb>::newMouseCommand defined in client_app_v8datamodel_workspace.cpp.obj


// from tests/NativeCloneToolTrial.cpp
// dedup: RBX::TToolVerb<class RBX::CloneTool,class RBX::RunStateVerb>::newMouseCommand defined in client_app_v8datamodel_workspace.cpp.obj
// from tests/NativeFlatToolTrial.cpp
// dedup: RBX::TToolVerb<class RBX::FlatTool,class RBX::RunStateVerb>::newMouseCommand defined in client_app_v8datamodel_workspace.cpp.obj
// from tests/NativeGameToolFactoryTrial.cpp
// dedup: RBX::TToolVerb<class RBX::GameTool,class RBX::RunStateVerb>::newMouseCommand defined in client_app_v8datamodel_workspace.cpp.obj


// from tests/NativeGlueToolFactoryTrial.cpp
// dedup: RBX::TToolVerb<class RBX::GlueTool,class RBX::RunStateVerb>::newMouseCommand defined in client_app_v8datamodel_workspace.cpp.obj
// from tests/NativeGrabToolTrial.cpp
// dedup: RBX::TToolVerb<class RBX::GrabTool,class RBX::RunStateVerb>::newMouseCommand defined in client_app_v8datamodel_workspace.cpp.obj
// from tests/NativeHammerWorkerTrial.cpp
// dedup: RBX::TToolVerb<class RBX::HammerTool,class RBX::RunStateVerb>::newMouseCommand defined in client_app_v8datamodel_workspace.cpp.obj
// from tests/NativeHingeToolFactoryTrial.cpp
// dedup: RBX::TToolVerb<class RBX::HingeTool,class RBX::RunStateVerb>::newMouseCommand defined in client_app_v8datamodel_workspace.cpp.obj
// from tests/NativeInletToolFactoryTrial.cpp
// dedup: RBX::TToolVerb<class RBX::InletTool,class RBX::RunStateVerb>::newMouseCommand defined in client_app_v8datamodel_workspace.cpp.obj
// from tests/NativeLaserTrial.cpp
// dedup: RBX::TToolVerb<class RBX::LaserTool,class RBX::RunStateVerb>::newMouseCommand defined in client_app_v8datamodel_workspace.cpp.obj
// from tests/NativeLeftMotorToolFactoryTrial.cpp
// dedup: RBX::TToolVerb<class RBX::LeftMotorTool,class RBX::RunStateVerb>::newMouseCommand defined in client_app_v8datamodel_workspace.cpp.obj
// from tests/NativeModelSetFrontToolFactoryTrial.cpp
template<> MouseCommand* TToolVerb<ModelSetFrontTool, RunStateVerb>::newMouseCommand() { return new ModelSetFrontTool(dataModel->getWorkspace()); }
// from tests/NativeModelToolsTrial.cpp
// dedup: RBX::TToolVerb<class RBX::AnchorTool,class RBX::RunStateVerb>::newMouseCommand defined in client_app_v8datamodel_workspace.cpp.obj
// dedup: RBX::TToolVerb<class RBX::LockTool,class RBX::RunStateVerb>::newMouseCommand defined in client_app_v8datamodel_workspace.cpp.obj
// from tests/NativeNullToolFactoryTrial.cpp
template<> MouseCommand* TToolVerb<NullTool,RunStateVerb>::newMouseCommand() {
    return new NullTool(this->dataModel->getWorkspace());
}
// from tests/NativeOscillateMotorToolFactoryTrial.cpp
// dedup: RBX::TToolVerb<class RBX::OscillateMotorTool,class RBX::RunStateVerb>::newMouseCommand defined in client_app_v8datamodel_workspace.cpp.obj
// from tests/NativePartToolsFactoriesTrial.cpp
// dedup: RBX::TToolVerb<class RBX::FillTool,class RBX::RunStateVerb>::newMouseCommand defined in client_app_v8datamodel_workspace.cpp.obj
// dedup: RBX::TToolVerb<class RBX::DropperTool,class RBX::RunStateVerb>::newMouseCommand defined in client_app_v8datamodel_workspace.cpp.obj
// dedup: RBX::TToolVerb<class RBX::ModelSetPrimaryPartTool,class RBX::RunStateVerb>::newMouseCommand defined in client_app_v8datamodel_workspace.cpp.obj
// from tests/NativeResizeToolFactoryTrial.cpp
template<> MouseCommand* TToolVerb<ResizeTool, RunStateVerb>::newMouseCommand() {
    return new ResizeTool(dataModel->getWorkspace());
}
// from tests/NativeRightMotorToolFactoryTrial.cpp
// dedup: RBX::TToolVerb<class RBX::RightMotorTool,class RBX::RunStateVerb>::newMouseCommand defined in client_app_v8datamodel_workspace.cpp.obj
// from tests/NativeRocketWorkerTrial.cpp
template<> MouseCommand* TToolVerb<RocketTool,RunStateVerb>::newMouseCommand() { return new RocketTool(dataModel->getWorkspace()); }
// from tests/NativeSlingshotWorkerTrial.cpp
template<> MouseCommand* TToolVerb<SlingshotTool,RunStateVerb>::newMouseCommand() { return new SlingshotTool(dataModel->getWorkspace()); }
// from tests/NativeStudsToolFactoryTrial.cpp
// dedup: RBX::TToolVerb<class RBX::StudsTool,class RBX::RunStateVerb>::newMouseCommand defined in client_app_v8datamodel_workspace.cpp.obj
// from tests/NativeToolCheckedTrial.cpp
// from tests/NativeWeldToolFactoryTrial.cpp
// dedup: RBX::TToolVerb<class RBX::WeldTool,class RBX::RunStateVerb>::newMouseCommand defined in client_app_v8datamodel_workspace.cpp.obj
// Named<...>::getName for the tool classes (from the same trials).
// dedup: RBX::Named<class RBX::ArrowToolBase,&char * RBX::sAxisMoveTool>::getName defined in client_app_v8datamodel_workspace.cpp.obj


template<> const Name& Named<MouseCommand, sCloneTool>::getName() const { return NativeToolName<CloneTool>::get(); }
template<> const Name& Named<SurfaceTool, sFlatTool>::getName() const { return NativeToolName<FlatTool>::get(); }
template<> const Name& Named<MouseCommand, sGameTool>::getName() const {
    return NativeToolName<GameTool>::get();
}
// dedup: RBX::Named<class RBX::SurfaceTool,&char * RBX::sGlueTool>::getName defined in client_app_v8datamodel_workspace.cpp.obj
template<> const Name& Named<MouseCommand, sGrabTool>::getName() const { return NativeToolName<GrabTool>::get(); }

template<> const Name& Named<MouseCommand, sHammerTool>::getName() const { return NativeToolName<HammerTool>::get(); }
// dedup: RBX::Named<class RBX::SurfaceTool,&char * RBX::sHingeTool>::getName defined in client_app_v8datamodel_workspace.cpp.obj
// dedup: RBX::Named<class RBX::SurfaceTool,&char * RBX::sInletTool>::getName defined in client_app_v8datamodel_workspace.cpp.obj
template<> const Name& Named<MouseCommand, sLaserTool>::getName() const { return NativeToolName<LaserTool>::get(); }
// dedup: RBX::Named<class RBX::SurfaceTool,&char * RBX::sLeftMotorTool>::getName defined in client_app_v8datamodel_workspace.cpp.obj
template<> const Name& Named<SurfaceTool, sModelSetFrontTool>::getName() const { return NativeToolName<ModelSetFrontTool>::get(); }
template<> const Name& Named<ModelTool, sAnchorTool>::getName() const { return NativeToolName<AnchorTool>::get(); }
template<> const Name& Named<ModelTool, sLockTool>::getName() const { return NativeToolName<LockTool>::get(); }
// dedup: RBX::Named<class RBX::SurfaceTool,&char * RBX::sOscillateMotorTool>::getName defined in client_app_v8datamodel_workspace.cpp.obj

// dedup: RBX::Named<class RBX::PartTool,&char * RBX::sFillTool>::getName defined in revtp.obj
// dedup: RBX::Named<class RBX::PartTool,&char * RBX::sDropperTool>::getName defined in revtp.obj
// dedup: RBX::Named<class RBX::PartTool,&char * RBX::sModelSetPrimaryPartTool>::getName defined in revtp.obj
template<> const Name& Named<ArrowToolBase, sArrowTool>::getName() const { return NativeToolName<ArrowTool>::get(); }  // 005a1830
template<> const Name& Named<ArrowToolBase, sResizeTool>::getName() const {
    return NativeToolName<ResizeTool>::get();
}
// dedup: RBX::Named<class RBX::SurfaceTool,&char * RBX::sRightMotorTool>::getName defined in client_app_v8datamodel_workspace.cpp.obj
template<> const Name& Named<ShootTool,sRocketTool>::getName() const { return NativeToolName<RocketTool>::get(); }
template<> const Name& Named<ShootTool,sSlingshotTool>::getName() const { return NativeToolName<SlingshotTool>::get(); }
// dedup: RBX::Named<class RBX::SurfaceTool,&char * RBX::sStudsTool>::getName defined in client_app_v8datamodel_workspace.cpp.obj
// dedup: RBX::Named<class RBX::SurfaceTool,&char * RBX::sWeldTool>::getName defined in client_app_v8datamodel_workspace.cpp.obj
// isChecked: one template body, instantiated per tool (tests/NativeToolCheckedMultiTrial.cpp).
template<class Tool, class Base> bool TToolVerb<Tool, Base>::isChecked() const {
    MouseCommand* command = this->dataModel->getWorkspace()->getCurrentMouseCommand();
    if (command) return typeid(Tool) == typeid(*command);
    return false;
}
template bool TToolVerb<ArrowTool, RunStateVerb>::isChecked() const;
template bool TToolVerb<ResizeTool, RunStateVerb>::isChecked() const;
template bool TToolVerb<AxisMoveTool, RunStateVerb>::isChecked() const;
template bool TToolVerb<FlatTool, RunStateVerb>::isChecked() const;
template bool TToolVerb<GlueTool, RunStateVerb>::isChecked() const;
template bool TToolVerb<WeldTool, RunStateVerb>::isChecked() const;
template bool TToolVerb<StudsTool, RunStateVerb>::isChecked() const;
template bool TToolVerb<InletTool, RunStateVerb>::isChecked() const;
template bool TToolVerb<HingeTool, RunStateVerb>::isChecked() const;
template bool TToolVerb<RightMotorTool, RunStateVerb>::isChecked() const;
template bool TToolVerb<LeftMotorTool, RunStateVerb>::isChecked() const;
template bool TToolVerb<OscillateMotorTool, RunStateVerb>::isChecked() const;
template bool TToolVerb<ModelSetFrontTool, RunStateVerb>::isChecked() const;
template bool TToolVerb<ModelSetPrimaryPartTool, RunStateVerb>::isChecked() const;
template bool TToolVerb<AnchorTool, RunStateVerb>::isChecked() const;
template bool TToolVerb<LockTool, RunStateVerb>::isChecked() const;
template bool TToolVerb<FillTool, RunStateVerb>::isChecked() const;
template bool TToolVerb<DropperTool, RunStateVerb>::isChecked() const;
template bool TToolVerb<NullTool, RunStateVerb>::isChecked() const;
template bool TToolVerb<GameTool, RunStateVerb>::isChecked() const;
template bool TToolVerb<GrabTool, RunStateVerb>::isChecked() const;
template bool TToolVerb<CloneTool, RunStateVerb>::isChecked() const;
template bool TToolVerb<HammerTool, RunStateVerb>::isChecked() const;
template bool TToolVerb<SlingshotTool, RunStateVerb>::isChecked() const;
template bool TToolVerb<RocketTool, RunStateVerb>::isChecked() const;
template bool TToolVerb<LaserTool, RunStateVerb>::isChecked() const;
}

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class std::auto_ptr<RBX::MouseCommand>;
