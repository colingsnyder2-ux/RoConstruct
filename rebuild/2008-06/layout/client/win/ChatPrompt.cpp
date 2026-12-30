// ChatPrompt.cpp
// CChatPrompt, CSelectionCaption, COutputView, and CStandardOutputView.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#define _ATL_APARTMENT_THREADED
#include <atlbase.h>
#include <atlcom.h>
#include "CBrowserView.h"
#include "CBrowserDoc.h"
#include <SensAPI.h>
#include "util/Http.h"
#include "CRobloxDoc.h"
#include "LogManager.h"
#include "CChatPrompt.h"
#include "Network/Players.h"
#include "v8datamodel/DataModel.h"
#include "ChatEnter.h"
#include "v8tree/ServiceFind.h"
#include "CSelectionCaption.h"
#include "COutputView.h"
#include <atlenc.h>
#include "CWebToolbox.h"
#include "DHTMLWindow.h"
#include "CContent.h"
#include "Network/Client.h"
#include "LuaHtmlBinder.h" // CLuaHtmlView (CHtmlView base, CLuaFunction pointer +0xfc)
#include "v8datamodel/Workspace.h"
#include "reflection/Metadata.h"
#include "v8xml/SerializerV2.h"
#include "CInsertObjectDialog.h"
#include "InsertObject.h"
#include "v8datamodel/Decal.h"
#include "v8datamodel/SpecialShape.h"
#include "util/Sound.h"
#include "ClipboardVerbs.h"
#include <intrin.h>
#include "util/LDrawEntities.h"


IMPLEMENT_DYNCREATE(CChatPrompt, CEditView)

CChatPrompt::CChatPrompt() : hostWindow(0), players(0) {}

// bind the chat widget to a DataModel and its player service.
void CChatPrompt::bind(RBX::DataModel* model, CWnd* host)
{
	context = RBX::shared_from(model);
	RBX::DataModel::Lock lock(context);
	if (chat)
	{
		chat->owner = 0;
		chat->setParent(0);
		chat.reset();
	}
	hostWindow = host;
	players = model ? model->create<RBX::Network::Players>() : 0;
	if (model)
	{
		chat = RBX::Creatable<RBX::Instance>::create<ChatEnter>();
		chat->owner = this;
		chat->setParent(model->guiHooks.get());
	}
	if (m_hWnd)
		EnableWindow(players != 0);
}

CChatPrompt::~CChatPrompt()
{
	bind(NULL, NULL);
}

ChatEnter::ChatEnter() {}

ChatEnter::~ChatEnter() {}

// Opens the chat box when the slash key is pressed.
RBX::GuiResponse ChatEnter::process(const RBX::GuiEvent& event)
{
	if (event.eventType == RBX::UIEvent::KEY_DOWN && event.key == SDLK_SLASH)
	{
		owner->PostMessage(WM_USER + 0x68, 0, 0);
		return RBX::GuiResponse::used();
	}
	return RBX::GuiResponse::notUsed();
}

const char* chatPromptText = "To chat click here or press the \"/\" key";

BEGIN_MESSAGE_MAP(CChatPrompt, CEditView)
ON_CONTROL_REFLECT(EN_CHANGE, OnChange)
ON_WM_CHAR()
ON_WM_SYSCHAR()
ON_MESSAGE(WM_USER + 0x68, OnFocusMessage)
ON_CONTROL_REFLECT(EN_SETFOCUS, OnSetFocusReflect)
ON_WM_CREATE()
ON_WM_CTLCOLOR_REFLECT()
END_MESSAGE_MAP()

// Removes scrollbars and starts the box disabled.
BOOL CChatPrompt::PreCreateWindow(CREATESTRUCT& cs)
{
	if (!CEditView::PreCreateWindow(cs))
		return FALSE;
	cs.style &= ~(WS_VSCROLL | WS_HSCROLL | ES_AUTOHSCROLL);
	cs.style |= WS_DISABLED;
	return TRUE;
}

void CChatPrompt::OnChange() {}

// Clears the placeholder text on focus.
void CChatPrompt::OnSetFocusReflect()
{
	CString text;
	GetWindowText(text);
	if (text.Compare(chatPromptText) == 0)
		SetWindowText("");
}

// Sets the dark brush, bold font and placeholder text.
int CChatPrompt::OnCreate(LPCREATESTRUCT cs)
{
	brush.Attach(CreateSolidBrush(0x404040));
	if (CEditView::OnCreate(cs) == -1)
		return -1;
	SetFont(XTPPaintManager()->GetRegularBoldFont());
	SetWindowText(chatPromptText);
	return 0;
}

void CChatPrompt::OnSysChar(UINT, UINT, UINT)
{
	Default();
}

// Sends the chat on Enter and cancels back to the view on Escape.
void CChatPrompt::OnChar(UINT ch, UINT, UINT)
{
	if (ch != VK_RETURN)
	{
		if (ch != VK_ESCAPE)
		{
			Default();
			return;
		}
		SetWindowText(chatPromptText);
		hostWindow->SetFocus();
		return;
	}
	CString text;
	GetWindowText(text);
	if (players && !text.IsEmpty())
	{
		try
		{
			{
				RBX::DataModel::Lock lock(context);
				players->chat(std::string(static_cast<const char*>(text)));
			}
			SetWindowText(chatPromptText);
		}
		catch (const std::exception&)
		{
		}
	}
	hostWindow->SetFocus();
}

LRESULT CChatPrompt::OnFocusMessage(WPARAM, LPARAM)
{
	SetFocus();
	return 0;
}

// Picks light colours while focused and dark ones otherwise.
HBRUSH CChatPrompt::CtlColor(CDC* dc, UINT)
{
	if (GetFocus() == this)
	{
		dc->SetTextColor(0);
		dc->SetBkColor(0x00fae6e6);
	}
	else
	{
		dc->SetTextColor(0x00c8ffff);
		dc->SetBkColor(0x00404040);
	}
	return brush;
}

// Builds the caption from the selection's common class, name and count.
void CSelectionCaption::updateCaption()
{
	if (!m_hWnd)
		return;
	CString caption;
	std::string name;
	if (selection)
	{
		RBX::DataModel::Lock request(dataModel);
		std::vector<boost::shared_ptr<RBX::Instance> >::const_iterator it = selection->selection->begin();
		if (it != selection->selection->end())
		{
			name = (*it)->getName();
			const RBX::Name* commonClass = &(*it)->getClassName();
			while (++it != selection->selection->end())
			{
				if ((*it)->getName() != name)
				{
					name = "";
					if (!commonClass)
						break;
				}
				if (&(*it)->getClassName() != commonClass)
				{
					commonClass = 0;
					if (name == "")
						break;
				}
			}
			if (commonClass)
			{
				if (name != "")
				{
					if (selection->selection->size() > 1)
					{
						const char* className = commonClass->name.c_str();
						caption.Format(0xb5, className, name.c_str(), static_cast<int>(selection->selection->size()));
					}
					else
					{
						const char* className = commonClass->name.c_str();
						caption.Format(0xb4, className, name.c_str());
					}
				}
				else
					caption.Format(0xb6, commonClass->name.c_str(), static_cast<int>(selection->selection->size()));
			}
			else
				caption.Format(0xb7, static_cast<int>(selection->selection->size()));
		}
	}
	UpdateCaption(caption, NULL);
}

IMPLEMENT_DYNAMIC(CSelectionCaption, CStatic)

BEGIN_MESSAGE_MAP(CSelectionCaption, CWnd)
ON_WM_CREATE()
END_MESSAGE_MAP()

CSelectionCaption::CSelectionCaption() {}

bool CSelectionCaption::filter(
    const RBX::Selection*, const RBX::SelectionChanged&, const RBX::Selection*, const RBX::SelectionChanged&)
{
	return true;
}

BOOL CSelectionCaption::PreCreateWindow(CREATESTRUCT& create)
{
	return CWnd::PreCreateWindow(create);
}

BOOL CSelectionCaption::Create(LPCTSTR text, DWORD style, const RECT& bounds, CWnd* parent, UINT id)
{
	return CStatic::Create(text, style, bounds, parent, id);
}

// Fills in the caption on creation.
int CSelectionCaption::OnCreate(LPCREATESTRUCT)
{
	if (Default() == -1)
		return -1;
	refresh();
	return 0;
}

void CSelectionCaption::onMarshaledEvent(const RBX::Selection*, RBX::SelectionChanged)
{
	updateCaption();
}

typedef RBX::Notifier<RBX::Selection, RBX::SelectionChanged> SelectionNotifier;

CSelectionCaption::~CSelectionCaption()
{
	RBX::DataModel::Lock lock(dataModel);
	SelectionNotifier::disconnect(selection, this);
}

// Moves the selection listener to a new data model.
void CSelectionCaption::update(boost::shared_ptr<RBX::DataModel> model, boost::shared_ptr<RBX::DataModel>)
{
	{
		RBX::DataModel::Lock lock(dataModel);
		SelectionNotifier::disconnect(selection, this);
		selection.reset();
	}
	dataModel.reset();
	if (model)
	{
		dataModel = model;
		RBX::DataModel::Lock lock(dataModel);
		selection = RBX::shared_from(RBX::ServiceProvider::create<RBX::Selection>(dataModel.get()));
		SelectionNotifier::connect(selection, this);
	}
	if (!selection)
		updateCaption();
}

#define WM_STANDARD_OUT_MESSAGE (WM_USER + 0x65)

IMPLEMENT_DYNAMIC(COutputView, CSecureHtmlView)

COutputView::COutputView() {}

void COutputView::OnInitialUpdate()
{
	CSecureHtmlView::OnInitialUpdate();
	LoadFromResource(IDR_HTML_OUTPUT);
}

// Finds the output element once the page has loaded.
void COutputView::OnDocumentComplete(LPCTSTR)
{
	document = GetHtmlDocument();
	if (document)
	{
		CComPtr<IHTMLElementCollection> all;
		document->get_all(&all);
		CComPtr<IDispatch> item;
		all->item(CComVariant("output"), CComVariant(), &item);
		output = item;
	}
	else
	{
		output.Release();
	}
}

// Appends a line, scrolls to it and drops the oldest beyond a fixed limit.
void COutputView::appendElement(IHTMLElement* element)
{
	CComQIPtr<IHTMLDOMNode> node(element);
	CComPtr<IHTMLDOMNode> appended;
	if (output->appendChild(node, &appended) == S_OK)
	{
		element->scrollIntoView(CComVariant((short)0));
		nodes.push_back(node);
		if (nodes.size() > 250)
		{
			CComPtr<IHTMLDOMNode> removed;
			output->removeChild(nodes.front(), &removed);
			nodes.pop_front();
		}
	}
}

IMPLEMENT_DYNCREATE(CStandardOutputView, COutputView)

BEGIN_MESSAGE_MAP(CStandardOutputView, COutputView)
ON_MESSAGE(WM_STANDARD_OUT_MESSAGE, OnStandardOutMessage)
END_MESSAGE_MAP()

// Subscribes to standard output messages.
CStandardOutputView::CStandardOutputView()
{
	restrictDownloads = true;
	boost::mutex::scoped_lock lock(RBX::StandardOut::singleton()->sync);
	RBX::Notifier<RBX::StandardOut, RBX::StandardOutMessage>::connect(RBX::StandardOut::singleton(), this);
}

CStandardOutputView::~CStandardOutputView()
{
	boost::mutex::scoped_lock lock(RBX::StandardOut::singleton()->sync);
	RBX::Notifier<RBX::StandardOut, RBX::StandardOutMessage>::disconnect(RBX::StandardOut::singleton(), this);
}

// Queues a message and posts a window message to process it on the UI thread.
void CStandardOutputView::onEvent(const RBX::StandardOut*, RBX::StandardOutMessage message)
{
	boost::mutex::scoped_lock lock(messagesLock);
	if (messages.empty())
		::PostMessage(m_hWnd, WM_STANDARD_OUT_MESSAGE, 0, 0);
	messages.push_back(message);
	if (messages.size() > 250)
		messages.pop_front();
}

// Escapes a message and adds it as styled HTML with an optional timestamp.
void CStandardOutputView::appendMessage(RBX::MessageType type, const char* message, __time64_t time)
{
	CStringW text(message);
	CStringW escaped;
	int length = ATL::EscapeXML(text, text.GetLength(), NULL, 0);
	ATL::EscapeXML(text, text.GetLength(), escaped.GetBufferSetLength(length), length);
	escaped.ReleaseBuffer();

	CStringW html;
	if (type != RBX::MESSAGE_OUTPUT && time != 0)
	{
		char buffer[32];
		_ctime64_s(buffer, 32, &time);
		html = buffer;
		html += " - ";
	}
	switch (type)
	{
	case RBX::MESSAGE_INFO:
		html += "<FONT color=\"blue\">";
		html += escaped;
		html += "</FONT>";
		break;
	case RBX::MESSAGE_WARNING:
		html += "<STRONG><FONT color=\"orange\">";
		html += escaped;
		html += "</FONT>";
		break;
	case RBX::MESSAGE_ERROR:
		html += "<STRONG><FONT color=\"red\">";
		html += escaped;
		html += "</FONT>";
		break;
	case RBX::MESSAGE_OUTPUT:
		html += escaped;
		break;
	}

	CComPtr<IHTMLElement> element;
	if (document)
	{
		document->createElement(CComBSTR("DIV"), &element);
		element->put_innerHTML(CComBSTR(html));
		appendElement(element);
	}
}

// Drains the queued messages into the view.
LRESULT CStandardOutputView::OnStandardOutMessage(WPARAM, LPARAM)
{
	for (;;)
	{
		std::string text;
		RBX::MessageType type;
		__time64_t time;
		{
			boost::mutex::scoped_lock lock(messagesLock);
			if (messages.empty())
				break;
			if (messages.size() > 250)
			{
				messages.pop_front();
				continue;
			}
			type = messages.front().type;
			text = messages.front().message;
			time = messages.front().time;
			messages.pop_front();
		}
		appendMessage(type, text.c_str(), time);
	}
	return 0;
}

