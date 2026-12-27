// StandardVerbs.cpp
// Verbs that toggle mouse tools on and off.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "StandardVerbs.h"
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Workspace.h"
#include "tool/AxisMoveTool.h"
#include "tool/ResizeTool.h"
#include "tool/ModelTools.h"
#include "tool/SurfaceTools.h"
#include "tool/FlatTool.h"
#include "tool/BasicMouseTools.h"
#include "tool/NullTool.h"
#include "tool/ShootTools.h"
#include "v8datamodel/ToolsPart.h"

namespace RBX
{
	// Toggles the tool: clears it if active, otherwise installs a new one.
	template<class Tool, class Base> void TToolVerb<Tool, Base>::doIt(IDataState*)
	{
		if (isChecked())
			dataModel->getWorkspace()->setNullMouseCommand();
		else
			dataModel->getWorkspace()->setMouseCommand(newMouseCommand());
	}

	// True when the current mouse command is this tool.
	template<class Tool, class Base> bool TToolVerb<Tool, Base>::isChecked() const
	{
	    MouseCommand* command = dataModel->getWorkspace()->getCurrentMouseCommand();
	    if (command) return typeid(Tool) == typeid(*command);
	    return false;
	}

	template<class Tool, class Base> MouseCommand* TToolVerb<Tool, Base>::newMouseCommand()
	{
		return new Tool(dataModel->getWorkspace());
	}

	StandardVerbs::StandardVerbs(DataModel* dm)
	    : playDelete(dm),
	      deleteSelection(dm),
	      selectAll(dm),
	      group(dm),
	      ungroup(dm),
	      weld(dm),
	      snap(dm),
	      duplicate(dm),
	      attach(dm),
	      track(dm),
	      follow(dm),
	      watch(dm),
	      anchor(dm),
	      translucent(dm),
	      canCollide(dm),
	      canNotSelect(dm),
	      allCanSelect(dm),
	      moveUpPlate(dm),
	      moveUpBrick(dm),
	      moveDown(dm),
	      rotate(dm),
	      tilt(dm),
	      primaryController(dm),
	      secondaryController(dm),
	      clearStarterpack(dm),
	      clearBackpack(dm),
	      run(dm),
	      stop(dm),
	      reset(dm),
	      firstPerson(dm),
	      stats(dm),
	      forceAssertion(dm),
	      engineStats(dm),
	      join(dm),
	      toolArrow(dm),
	      toolResize(dm),
	      toolAxisMove(dm),
	      toolFlat(dm),
	      toolGlue(dm),
	      toolWeld(dm),
	      toolStuds(dm),
	      toolInlet(dm),
	      toolHinge(dm),
	      toolRightMotor(dm),
	      toolLeftMotor(dm),
	      toolOscillateMotor(dm),
	      toolModelSetFront(dm),
	      toolModelSetPrimaryPart(dm),
	      toolAnchor(dm),
	      toolLock(dm),
	      toolFill(dm),
	      toolDropper(dm),
	      toolNull(dm),
	      toolGame(dm),
	      toolGrab(dm),
	      toolClone(dm),
	      toolHammer(dm),
	      toolSlingshot(dm),
	      toolRocket(dm),
	      toolLaser(dm)
	{
	}
}
