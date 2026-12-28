// COutputView.cpp
// HTML views for script output and standard output messages.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "COutputView.h"
#include "RobloxResource.h"
#include <atlenc.h>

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
