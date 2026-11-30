// =============================================================================
// MainFrm__CMainFrameDestructor.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/win/MainFrm__CMainFrameDestructor.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "CMainFrame.h"
#include "v8datamodel/ToolsPart.h"

CMainFrame::~CMainFrame()
{
    if (resource) {
        reinterpret_cast<CCmdTarget*>(resource)->InternalRelease();
        resource = NULL;
    }
    RBX::FillTool::color.removeListener(this);
}

// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
template class CXTPCommandBarsSiteBase<CMDIFrameWnd>;
template class CXTPFrameWndBase<CMDIFrameWnd>;
template class RBX::Listener<RBX::FillToolColor,RBX::BrickColor>;
template class RBX::Notifier<RBX::FillToolColor,RBX::BrickColor>;
template class boost::scoped_ptr<CDataModelPropGrid>;
template class boost::scoped_ptr<CSelectionCaption>;
template class boost::scoped_ptr<CXTSplitterWnd>;
template class std::_Vector_const_iterator<RBX::Listener<RBX::FillToolColor,RBX::BrickColor> *,std::allocator<RBX::Listener<RBX::FillToolColor,RBX::BrickColor> *> >;
template class std::_Vector_iterator<RBX::Listener<RBX::FillToolColor,RBX::BrickColor> *,std::allocator<RBX::Listener<RBX::FillToolColor,RBX::BrickColor> *> >;
template class std::vector<RBX::Listener<RBX::FillToolColor,RBX::BrickColor> *,std::allocator<RBX::Listener<RBX::FillToolColor,RBX::BrickColor> *> >;
