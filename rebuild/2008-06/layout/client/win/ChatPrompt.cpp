// =============================================================================
// ChatPrompt.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/win/ChatPrompt.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "CChatPrompt.h"
#include "ChatEnter.h"
#include "v8datamodel/DataModel.h"

IMPLEMENT_DYNCREATE(CChatPrompt, CEditView)

CChatPrompt::CChatPrompt() : hostWindow(0), players(0) {}

void CChatPrompt::bind(RBX::DataModel* model, CWnd* host) {
	context = RBX::shared_from(model);
	RBX::DataModel::Lock lock(context);
	if (chat) {
		chat->owner = 0;
		chat->setParent(0);
		chat.reset();
	}
	hostWindow = host;
	players = model ? model->create<RBX::Network::Players>() : 0;
	if (model) {
		chat = RBX::Creatable<RBX::Instance>::create<ChatEnter>();
		chat->owner = this;
		chat->setParent(model->guiHooks.get());
	}
	if (m_hWnd) EnableWindow(players != 0);
}


CChatPrompt::~CChatPrompt()
{
	bind(NULL, NULL);
}

// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
template class boost::shared_ptr<RBX::GuiRoot>;
