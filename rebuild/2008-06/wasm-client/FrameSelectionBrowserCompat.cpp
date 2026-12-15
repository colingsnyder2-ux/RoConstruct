// Browser: two members whose native units cannot build against the browser MFC shim.
//
//  - collectSelection (native-classes/CWorkspaceSelection.cpp): the helper CWorkspace::writeXmlSelection binds per selected
//    Instance. CWorkspaceSelection.cpp itself includes the ATL CWorkspace class; the helper needs only the serializer, so it
//    is defined here with the native body. Used by the selection copy/cut/duplicate verbs.
//  - CMainFrame::ActivateFrame (0042eee0): the original is a one-instruction tail jump to MFC's CFrameWnd::ActivateFrame
//    in the statically linked MFC. The shim CFrameWnd has no such member, so this does what MFC's does for the shim's
//    window state: a frame that is not yet visible is shown normally (nCmdShow -1), and nCmdShow is applied.
#include <boost/shared_ptr.hpp>
#include "CMainFrame.h"
#include "v8datamodel/DataModel.h"
#include "v8xml/SerializerV2.h"

void __cdecl collectSelection(XmlElement* root, boost::shared_ptr<RBX::Instance> instance)
{
	if (XmlElement* node = instance->write())
		root->addChild(node);
}

void CMainFrame::ActivateFrame(int nCmdShow)
{
	if (nCmdShow == -1 && !IsWindowVisible())
		nCmdShow = SW_SHOWNORMAL;
	if (nCmdShow != -1)
		ShowWindow(nCmdShow);
}
