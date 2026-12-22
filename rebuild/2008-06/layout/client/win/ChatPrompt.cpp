#include "CChatPrompt.h"
#include "ChatEnter.h"
#include "v8datamodel/DataModel.h"
#include <afxext.h>

IMPLEMENT_DYNCREATE(CChatPrompt, CEditView)

CChatPrompt::CChatPrompt() : hostWindow(0), players(0) {}

// 00412800: bind the chat widget to a DataModel and its player service.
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

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).

CChatPrompt::~CChatPrompt()
{
    bind(NULL, NULL);
}

ChatEnter::ChatEnter() {}
ChatEnter::~ChatEnter() {}

// 2008-06 native ChatEnter::process (inactive), the GuiTarget::process override of the chat widget (ChatEnter.h).
// It sits with CChatPrompt in the application range 00411000 (ChatEnter ctor / dtor in ChatEnter.cpp).

// 00411300: thiscall on the GuiTarget subobject (owner at +0x14 = GuiTarget vptr +4, GuiItem focus +8, guiSize +0x10,
// ChatEnter::owner after them), hidden GuiResponse return, `ret 8`. A KEY_DOWN (10) of SDLK_SLASH (0x2f) posts
// WM_USER + 0x68 (0x468, CChatPrompt::OnFocusMessage in its message map) to the prompt window (m_hWnd +0x20) and
// returns GuiResponse::used() {USED, NULL}; anything else returns notUsed() {NOT_USED, NULL}.
RBX::GuiResponse ChatEnter::process(const RBX::GuiEvent& event)
{
	if (event.eventType == RBX::UIEvent::KEY_DOWN && event.key == SDLK_SLASH)
	{
		owner->PostMessage(WM_USER + 0x68, 0, 0);
		return RBX::GuiResponse::used();
	}
	return RBX::GuiResponse::notUsed();
}

// 2008-06 exact CChatPrompt destructor.

template class boost::shared_ptr<RBX::GuiRoot>;
