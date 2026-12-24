// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "CMainFrame.h"
#include "ViewVerbs.h"
#include "CRobloxView.h"
#include <G3D/System.h>
#include "ClipboardVerbs.h"
#include "StandardVerbs.h"
#include <string>
#include <afxwin.h>
#include <sstream>
#include <algorithm>
#include <boost/bind.hpp>
#include <intrin.h>
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Selection.h"
#include "v8datamodel/Workspace.h"
#include "v8xml/SerializerV2.h"
#include "v8xml/XmlSerializer.h"
#include "tool/ToolsArrow.h"
#include "../../../../tests/NativeAxisMoveToolTrial.h"
#include "../../../../tests/NativeCloneToolTrial.h"
#include "../../../../tests/NativeFlatToolTrial.h"
#include "../../../../tests/NativeGameToolTrial.h"
#include "../../../../tests/NativeSurfaceSiblingsTrial.h"
#include "../../../../tests/NativeGrabToolTrial.h"
#include "../../../../tests/NativeHammerWorkerTrial.h"
#include "../../../../tests/NativeLaserTrial.h"
#include "../../../../tests/NativeModelToolsTrial.h"
#include "tool/NullTool.h"
#include "v8datamodel/ToolsPart.h"
#include "../../../../tests/NativeResizeToolTrial.h"
#include "../../../../tests/NativeRocketWorkerTrial.h"
#include "../../../../tests/NativeSlingshotWorkerTrial.h"
#include "tool/GroupDragTool.h"
#include "v8datamodel/PartInstance.h"
#include "tool/PartDragTool.h"
#include <typeinfo>

void use()
{
	CutVerb x(0);
}

using namespace RBX;
void __cdecl collectSelection(XmlElement*, boost::shared_ptr<Instance>);

namespace RBX
{
	inline const Name& Verb::getName() const
	{
		return name;
	}

	void recordCameraHistory(const char*, const Instance*);
}

void CopyVerb::doIt(IDataState*)
{
	XmlElement* root = SerializerV2::newRootElement();
	Selection* selected = dataModel ? dataModel->create<Selection>() : NULL;
	std::for_each(selected->selection->begin(), selected->selection->end(), boost::bind(&collectSelection, root, _1));
	std::ostringstream stream(std::ios::out);
	TextXmlWriter writer(stream);
	writer.serialize(root);
	delete root;
	if (OpenClipboard(AfxGetMainWnd()->m_hWnd))
	{
		EmptyClipboard();
		std::string text = stream.str();
		HGLOBAL memory = GlobalAlloc(GMEM_MOVEABLE, text.length() + 1);
		char* destination = static_cast<char*>(GlobalLock(memory));
		strcpy(destination, text.c_str());
		GlobalUnlock(memory);
		SetClipboardData(getClipboardFormat(), memory);
		CloseClipboard();
	}
}

void PasteVerb::doIt(IDataState* state)
{
	if (dataModel->findFirstChildByName("NetworkClient"))
		return;
	if (!OpenClipboard(AfxGetMainWnd()->m_hWnd))
		return;
	HGLOBAL data = GetClipboardData(getClipboardFormat());
	const char* text = static_cast<const char*>(GlobalLock(data));
	std::vector<boost::shared_ptr<Instance> > instances;
	{
		std::istringstream input(text, std::ios::in);
		TextXmlParser parser(input.rdbuf());
		std::auto_ptr<XmlElement> root(parser.parse());
		Selection* selected = dataModel ? dataModel->create<Selection>() : NULL;
		Instance* parent = pasteInto && selected->size() == 1 ? selected->front().get() : dataModel->getWorkspace();
		InsertMode mode = pasteInto ? INSERT_TO_TREE : INSERT_TO_3D_VIEW;
		SerializerV2 serializer;
		serializer.loadInstances(root.get(), instances);
		dataModel->getWorkspace()->insertInstances(instances, parent, mode, SUPPRESS_PROMPTS);
		selected->setSelection(instances.begin(), instances.end());
	}
	GlobalUnlock(data);
	CloseClipboard();
	const Name& verbName = getName();
	_ReadWriteBarrier();
	recordCameraHistory(verbName.c_str(), dataModel);
	state->setDirty(true);
}

template class std::_Container_base_aux_alloc_real<std::allocator<std::pair<RBX::InstanceHandle const, int> > >;
template class std::_Container_base_aux_alloc_real<std::allocator<std::pair<std::string const, std::string> > >;
template class std::_Tmap_traits<RBX::InstanceHandle, int, std::less<RBX::InstanceHandle>,
    std::allocator<std::pair<RBX::InstanceHandle const, int> >, 0>;
template class std::_Tree<std::_Tmap_traits<RBX::InstanceHandle, int, std::less<RBX::InstanceHandle>,
    std::allocator<std::pair<RBX::InstanceHandle const, int> >, 0> >;
template class std::_Tree<std::_Tmap_traits<std::string, std::string, std::less<std::string>,
    std::allocator<std::pair<std::string const, std::string> >, 0> >;
template class std::allocator<std::_Tree_nod<std::_Tmap_traits<RBX::InstanceHandle, int, std::less<RBX::InstanceHandle>,
    std::allocator<std::pair<RBX::InstanceHandle const, int> >, 0> >::_Node*>;
template class std::allocator<std::_Tree_nod<std::_Tmap_traits<std::string, std::string, std::less<std::string>,
    std::allocator<std::pair<std::string const, std::string> >, 0> >::_Node*>;
template class std::map<RBX::InstanceHandle, int, std::less<RBX::InstanceHandle>,
    std::allocator<std::pair<RBX::InstanceHandle const, int> > >;
template class std::map<std::string, std::string, std::less<std::string>,
    std::allocator<std::pair<std::string const, std::string> > >;

template class boost::_bi::value<XmlElement*>;
template class std::_Container_base_aux_alloc_real<std::allocator<XmlElement*> >;
template class std::_Deque_map<XmlElement*, std::allocator<XmlElement*> >;
template class std::_Deque_val<XmlElement*, std::allocator<XmlElement*> >;
template class std::allocator<std::pair<std::string const, std::string> >;

#define VIEWVERBS_MAINFRAME_HEADER_COMPILES
#ifdef VIEWVERBS_MAINFRAME_HEADER_COMPILES
static CMainFrame* mainFrame()
{
	return static_cast<CMainFrame*>(AfxGetApp()->m_pMainWnd);
}
#endif

#ifdef VIEWVERBS_OWNS_SHARD_BODIES
void HelpCommand::doIt(RBX::IDataState*)
{
	view->PostMessage(WM_COMMAND, 0x80fd);
}

#ifdef VIEWVERBS_MAINFRAME_HEADER_COMPILES
bool ToggleFullscreenVerb::isChecked() const
{
	return mainFrame()->stateF8;
}
#endif

void ToggleFullscreenVerb::doIt(RBX::IDataState*)
{
	AfxGetApp()->m_pMainWnd->PostMessage(WM_COMMAND, 0x80f4);
}
#endif

void LockPlayModeVerb::doIt(RBX::IDataState*)
{
	AfxGetApp()->m_pMainWnd->PostMessage(WM_COMMAND, 0x80ff);
}

ToggleIDEModeVerb::ToggleIDEModeVerb(RBX::VerbContainer* c)
    : RBX::Verb(c, std::string("TogglePlayMode")),
      createdAt(G3D::System::getTick())
{
}

#ifdef VIEWVERBS_MAINFRAME_HEADER_COMPILES
bool ToggleIDEModeVerb::isEnabled() const
{
	double now = G3D::System::getTick();
	if (createdAt + 10.0 > now)
		return false;
	return !mainFrame()->state105;
}

bool ToggleIDEModeVerb::isChecked() const
{
	return !mainFrame()->state104;
}
#endif

void ToggleIDEModeVerb::doIt(RBX::IDataState*)
{
	if (isEnabled())
		AfxGetApp()->m_pMainWnd->PostMessage(WM_COMMAND, 0x80f5);
}

RBX::StandardVerbs::StandardVerbs(DataModel* dm)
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

#undef _RELEASEASSERT

namespace RBX
{
template<class Tool, class Base> bool TToolVerb<Tool, Base>::isChecked() const
{
    MouseCommand* command = this->dataModel->getWorkspace()->getCurrentMouseCommand();
    if (command) return typeid(Tool) == typeid(*command);
    return false;
}

#define TOOL_VERBS(M) \
    M(ArrowTool) M(ResizeTool) M(AxisMoveTool) M(FlatTool) M(GlueTool) M(WeldTool) \
    M(StudsTool) M(InletTool) M(HingeTool) M(RightMotorTool) M(LeftMotorTool) \
    M(OscillateMotorTool) M(ModelSetFrontTool) M(ModelSetPrimaryPartTool) M(AnchorTool) \
    M(LockTool) M(FillTool) M(DropperTool) M(NullTool) M(GameTool) M(GrabTool) \
    M(CloneTool) M(HammerTool) M(SlingshotTool) M(RocketTool) M(LaserTool)
#define INSTANTIATE(T) template bool TToolVerb<T, RunStateVerb>::isChecked() const;
TOOL_VERBS(INSTANTIATE)
#undef INSTANTIATE
#undef TOOL_VERBS
}
