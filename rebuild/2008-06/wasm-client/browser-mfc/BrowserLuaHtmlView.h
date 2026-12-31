#pragma once
// BROWSER ONLY (wasm-client): the embedded-page replacement for the MFC/ATL CLuaHtmlView of
// native-headers/LuaHtmlBinder2008/LuaHtmlBinder2008.h, which cannot build here (CHtmlView is an empty
// stub in afxhtml.h and the COM/MSHTML surface - IHTMLDocument2, attachEvent, CLuaFunction - does not
// exist in the browser stubs). The recovered DHTMLWindow workers (AppLeaves2008DHTMLWindow.cpp) only
// touch: view->callback->function, view->setBody, view->bindElement, view->unbindAll, view->Navigate
// and view->GetParentFrame()->CenterWindow()/ShowWindow()/SetWindowPos(). This header declares exactly
// that surface; BrowserDhtmlCompat.cpp implements it against an in-page <iframe> panel (RCDhtml in
// index.html) instead of a separate MSHTML frame window - embedded in the page, never window.open.
#include "afxwin.h"              // BOOL/UINT + the browser MFC stubs (Marshaller2008.h got there first in includers)
#include "script/ThreadRef.h"    // RBX::Lua::FunctionRef, stored by doSetCallback at callback->function
#include <list>
#include <string>
#include <boost/shared_ptr.hpp>
#include <boost/signals/connection.hpp>

namespace RBX
{
	class DataModel;
	class Instance;
	namespace Reflection
	{
		class PropertyDescriptor;
	}
}

// The IMPORTED Lua callback slot, mirroring CLuaFunction's FunctionRef member (originally at +0x14 of the
// COM object; only this shape is used here). BROWSER DEVIATION: no COM identity - SetCallback stores the
// function and the embedded page's window.external.Call forwards args to rc_dhtml_on_call.
class CLuaFunction
{
public:
	RBX::Lua::FunctionRef function;
};

// Stand-in for the MFC parent frame of the original CHtmlView (GetParentFrame()). CenterWindow is a
// no-op (the CSS panel is always centered, like the 2008 CenterWindow()); ShowWindow/SetWindowPos drive
// the embedded panel's visibility/size.
class BrowserHtmlFrame
{
public:
	class CLuaHtmlView* view;
	void CenterWindow();                                        // 00417a10 doShow
	BOOL ShowWindow(int cmd);                                   // SW_SHOW / SW_HIDE
	BOOL SetWindowPos(const void* after, int x, int y, int cx, int cy, unsigned flags);
};

// The browser CLuaHtmlView. One instance per HtmlWindow (created by HtmlService:NewWindow() in
// BrowserDhtmlCompat.cpp), each owning one embedded panel id in the page.
class CLuaHtmlView
{
public:
	explicit CLuaHtmlView(int id);
	~CLuaHtmlView();

	// Workers called by the recovered DHTMLWindow do* methods (names/signatures theirs).
	void setBody(const char* html);             // 0042ae50: body put_innerHTML -> RCDhtml.setBody
	void bindElement(boost::shared_ptr<RBX::Instance> object,
	                 const RBX::Reflection::PropertyDescriptor& property,
	                 const char* htmlElementId);   // 0042c8c0: input element <-> property, two-way
	void unbindAll();                           // 0042b5f0: clears binders under the DataModel lock
	void Navigate(const char* url);             // 00417bd0 doNavigate: CHtmlView::Navigate -> RCDhtml.navigate
	BrowserHtmlFrame* GetParentFrame() { return &frame; }

	// Browser Binder machinery (the recovered CLuaHtmlView::Binder over IHTMLInputElement, reimplemented
	// over the embedded document): propertyChanged -> element value, element change -> property value.
	struct Binder
	{
		boost::shared_ptr<RBX::Instance> instance;
		const RBX::Reflection::PropertyDescriptor* descriptor;
		std::string elementId;
		boost::signals::scoped_connection connection;
	};
	void onPropertyChanged(const RBX::Reflection::PropertyDescriptor* changed,
	                       const RBX::Reflection::PropertyDescriptor& descriptor,
	                       const std::string& elementId);
	void updateElement(Binder& binder);

	BrowserHtmlFrame frame;                     // GetParentFrame() target (doShow/doResize)
	CLuaFunction* callback;                     // doSetCallback writes callback->function (00417b40)
	boost::shared_ptr<RBX::DataModel> dataModel;   // +0x100 original: Lock for unbindAll/bindElement, ScriptContext for Call
	int id;                                     // RCDhtml panel id (page-side)
	std::list<Binder> binders;
};
