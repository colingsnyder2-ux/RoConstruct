// MultiPlayerPane.cpp
// Multiplayer side pane that hosts the chat prompt.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "CMultiPlayerPane.h"
#include "CChatPrompt.h"
#include <afxpriv.h>

CMultiPlayerPane::CMultiPlayerPane() : chatPrompt(0) {}

CMultiPlayerPane::~CMultiPlayerPane() {}

IMPLEMENT_DYNAMIC(CMultiPlayerPane, CWnd)
BEGIN_MESSAGE_MAP(CMultiPlayerPane, CWnd)
ON_WM_SIZE()
ON_WM_DESTROY()
END_MESSAGE_MAP()

// Resizes the chat prompt with the pane.
void CMultiPlayerPane::OnSize(UINT type, int width, int height)
{
	if (type != SIZE_MINIMIZED && chatPrompt)
		chatPrompt->MoveWindow(0, 0, width, height, TRUE);
	Default();
}

void CMultiPlayerPane::OnDestroy()
{
	chatPrompt = 0;
	CWnd::OnDestroy();
}

// Creates the pane and binds a chat prompt to the data model.
BOOL CMultiPlayerPane::initialize(CWnd* parent, RBX::DataModel* model)
{
	if (!CWnd::Create(0, 0, WS_CHILD | WS_VISIBLE, CRect(0, 0, 0, 0), parent, 1002, 0))
		return FALSE;
	chatPrompt = static_cast<CChatPrompt*>(RUNTIME_CLASS(CChatPrompt)->CreateObject());
	if (!chatPrompt->Create(0, 0, WS_CHILD | WS_VISIBLE, CRect(0, 0, 0, 0), this, 1003, 0))
		return FALSE;
	chatPrompt->bind(model, parent);
	::SendMessage(chatPrompt->m_hWnd, WM_INITIALUPDATE, 0, 0);
	return TRUE;
}
