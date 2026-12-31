// BROWSER ONLY: embedded DHTML (HtmlService / HtmlWindow) for the WebAssembly client.
//
// The recovered 2008 classes (AppLeaves2008DHTMLWindow.cpp DHTMLWindow methods + descriptors,
// AppLeaves2008DHTMLWindowService.cpp service + Marshaller registry, AppLeaves2008Marshaller.cpp)
// are linked into the browser build with browser_source_compat.py patches (inline Marshaller post,
// browser CLuaHtmlView header, DocumentComplete raiser). What they cannot do here is the MFC/ATL view
// half: CHtmlView is an empty stub, there is no MSHTML/COM, and the parent frame was a separate OS
// window (doShow CenterWindow()+ShowWindow). This unit supplies that missing half against the page:
//
//   * CLuaHtmlView (browser-mfc/BrowserLuaHtmlView.h) - one embedded <iframe> panel per HtmlWindow,
//     driven through window.RCDhtml (index.html). No window.open popup: the panel is a centered
//     in-page div over the canvas, with the 2008 frame's close behaviour wired to its title bar.
//   * DHTMLWindowService::newWindow() - the reflected service function the demo place calls
//     (game:service("HtmlService"):NewWindow()). The 2008 NewWindow body is in the unrecovered
//     CLuaHtmlView unit; this is the browser equivalent: make the window, attach its view, parent it
//     to the service (askAddChild accepts only DHTMLWindow), create the hidden panel.
//   * JS -> C++ exports (EMSCRIPTEN_KEEPALIVE): iframe load raises the recovered
//     DocumentComplete(url) SignalDesc (browserRaiseDocumentComplete, appended by the compat patch),
//     title-bar close calls the recovered Close(), input change events feed Bind() property writes,
//     and window.external.Call(...) feeds SetCallback() Lua functions (the CLuaHtmlView::Binder /
//     CLuaFunction pair, reimplemented without COM: descriptor string values under a GameScript
//     impersonation, ScriptContext::call under the DataModel lock, as in LuaHtmlBinder2008.cpp and
//     CLuaFunction::Call).
//
// Deviations from the 2008 original, all browser-forced: single-threaded so Marshaller::post runs
// inline; SetBody writes this document's body (put_innerHTML) when same-origin and only falls back
// to srcdoc otherwise; Bind/external only work for same-origin frames (about:blank/srcdoc), which is
// also all the 2008 DOM binding could reach.
#include "AppLeaves2008/DHTMLWindow2008.h"   // DHTMLWindow, DHTMLWindowService, htmlMarshaller
#include "BrowserLuaHtmlView.h"              // browser CLuaHtmlView / CLuaFunction / BrowserHtmlFrame
#include "v8datamodel/DataModel.h"
#include "script/ScriptContext.h"
#include "script/ThreadRef.h"
#include "security/SecurityContext.h"
#include "util/standardout.h"
#include <emscripten.h>
#include <G3D/format.h>
#include <map>
#include <stdexcept>
#include <boost/bind.hpp>

namespace
{
	// ----- page bridge: window.RCDhtml.* (index.html, defined right after window.__mod) -----
	void dhtmlCreate(int id) { EM_ASM({ if (window.RCDhtml) RCDhtml.create($0); }, id); }
	void dhtmlNavigate(int id, const char* url) { EM_ASM({ if (window.RCDhtml) RCDhtml.navigate($0, UTF8ToString($1)); }, id, url); }
	void dhtmlSetBody(int id, const char* html) { EM_ASM({ if (window.RCDhtml) RCDhtml.setBody($0, UTF8ToString($1)); }, id, html); }
	void dhtmlShow(int id) { EM_ASM({ if (window.RCDhtml) RCDhtml.show($0); }, id); }
	void dhtmlHide(int id) { EM_ASM({ if (window.RCDhtml) RCDhtml.hide($0); }, id); }
	void dhtmlResize(int id, int x, int y) { EM_ASM({ if (window.RCDhtml) RCDhtml.resize($0, $1, $2); }, id, x, y); }
	void dhtmlSetValue(int id, const char* elementId, const char* value) { EM_ASM({ if (window.RCDhtml) RCDhtml.setValue($0, UTF8ToString($1), UTF8ToString($2)); }, id, elementId, value); }
	int dhtmlHasElement(int id, const char* elementId) { return EM_ASM_INT({ return (window.RCDhtml && RCDhtml.hasElement($0, UTF8ToString($1))) ? 1 : 0; }, id, elementId); }

	// id -> window/view. Views are leaked with their window (see CLuaHtmlView note in the header);
	// the registry holds the window weakly so a closed/collected window stops receiving page events.
	std::map<int, boost::weak_ptr<DHTMLWindow> > dhtmlWindows;
	std::map<int, CLuaHtmlView*> dhtmlViews;
	int dhtmlNextId = 1;

	boost::shared_ptr<DHTMLWindow> lockDhtmlWindow(int id)
	{
		std::map<int, boost::weak_ptr<DHTMLWindow> >::const_iterator it = dhtmlWindows.find(id);
		return it == dhtmlWindows.end() ? boost::shared_ptr<DHTMLWindow>() : it->second.lock();
	}

	CLuaHtmlView* findDhtmlView(int id)
	{
		std::map<int, CLuaHtmlView*>::const_iterator it = dhtmlViews.find(id);
		return it == dhtmlViews.end() ? NULL : it->second;
	}

	void printDhtmlWarning(const std::exception& e)
	{
		if (RBX::StandardOut::singleton())
			RBX::StandardOut::singleton()->print(RBX::MESSAGE_WARNING, "DHTML: %s", e.what());
	}
}

// ----- the browser CLuaHtmlView (recovered workers call these; bodies are the JS panel) -----
CLuaHtmlView::CLuaHtmlView(int viewId) : callback(NULL), id(viewId)
{
	frame.view = this;
}

CLuaHtmlView::~CLuaHtmlView()
{
	delete callback;
}

void BrowserHtmlFrame::CenterWindow()
{
	// The embedded panel is centered by CSS (the in-page equivalent of the 2008 CenterWindow()).
}

BOOL BrowserHtmlFrame::ShowWindow(int cmd)
{
	if (view)
	{
		if (cmd != SW_HIDE)
			dhtmlShow(view->id);
		else
			dhtmlHide(view->id);
	}
	return TRUE;
}

BOOL BrowserHtmlFrame::SetWindowPos(const void*, int, int, int cx, int cy, unsigned)
{
	if (view)
		dhtmlResize(view->id, cx, cy);
	return TRUE;
}

// 0042ae50 put_innerHTML: same-origin frames get the HTML written into their current body (no
// navigation, no second DocumentComplete - the demo's handler calls SetBody inside DocumentComplete).
void CLuaHtmlView::setBody(const char* html)
{
	dhtmlSetBody(id, html ? html : "");
}

void CLuaHtmlView::Navigate(const char* url)
{
	dhtmlNavigate(id, url ? url : "");
}

void CLuaHtmlView::updateElement(Binder& binder)
{
	std::string text;
	{
		RBX::Security::Impersonator impersonate(RBX::Security::GameScript);
		text = binder.descriptor->getStringValue(binder.instance.get());
	}
	dhtmlSetValue(id, binder.elementId.c_str(), text.c_str());
}

// 0042c8c0 bindElement, minus MSHTML: the element is looked up in the embedded document; a missing
// element throws the original "%s not found" (bindElement in LuaHtmlBinder2008.cpp:190).
void CLuaHtmlView::bindElement(boost::shared_ptr<RBX::Instance> object,
                               const RBX::Reflection::PropertyDescriptor& property,
                               const char* htmlElementId)
{
	if (!dhtmlHasElement(id, htmlElementId))
		throw std::runtime_error(G3D::format("%s not found", htmlElementId));

	std::list<Binder>::iterator it = binders.begin();
	for (; it != binders.end(); ++it)
	{
		if (it->elementId == htmlElementId && it->descriptor == &property &&
		    it->instance.get() == object.get())
		{
			updateElement(*it);
			return;
		}
	}

	Binder binder;
	binder.instance = object;
	binder.descriptor = &property;
	binder.elementId = htmlElementId;
	// PropBinding ctor 0042c630: connect instance propertyChanged (group 10 there; the browser
	// SignalDesc::connect used by ReplicationOwnerBrowserCompat takes no group).
	binder.connection = RBX::Instance::event_propertyChanged.connect(
		object.get(), boost::bind(&CLuaHtmlView::onPropertyChanged, this, _1, boost::cref(property),
		                          std::string(htmlElementId)));
	binders.push_back(binder);
	updateElement(binders.back());
}

// Binder::onPropertyChanged 0042c570: only the bound descriptor refreshes its element.
void CLuaHtmlView::onPropertyChanged(const RBX::Reflection::PropertyDescriptor* changed,
                                     const RBX::Reflection::PropertyDescriptor& descriptor,
                                     const std::string& elementId)
{
	if (changed != &descriptor)
		return;
	std::list<Binder>::iterator it = binders.begin();
	for (; it != binders.end(); ++it)
	{
		if (it->elementId == elementId && it->descriptor == &descriptor)
			updateElement(*it);
	}
}

// 0042b5f0 unbindAll: DataModel::Lock then clear (binders disconnect when their scoped connections die).
void CLuaHtmlView::unbindAll()
{
	RBX::DataModel::Lock lock(dataModel);
	binders.clear();
}

// ----- DHTMLWindow view wiring (declaration added to the generated header by compat_headers.py) -----
void DHTMLWindow::attachViewBrowser(CLuaHtmlView* view)
{
	this->view = view;
}

// Raised from the page when an embedded frame finishes loading; definition appended to the browser
// copy of AppLeaves2008DHTMLWindow.cpp by browser_source_compat.py (event_DocumentComplete is
// translation-unit local there).
extern void browserRaiseDocumentComplete(DHTMLWindow* window, const char* url);

// ----- HtmlService:NewWindow() -----
// Size args are the Dodge The Teapots of Doom! call shape (NewWindow(640, 240)); the demo calls
// NewWindow() bare, so both default to 0 = keep the panel's default size.
boost::shared_ptr<RBX::Instance> DHTMLWindowService::newWindow(int width, int height)
{
	// Creatable::create (Deleter ownership) like every other Instance subclass: a plain
	// shared_ptr(new DHTMLWindow) would checked_delete through the protected operator delete.
	boost::shared_ptr<DHTMLWindow> window = RBX::Creatable<RBX::Instance>::create<DHTMLWindow>();
	CLuaHtmlView* view = new CLuaHtmlView(dhtmlNextId++);
	view->callback = new CLuaFunction();

	// The view's DataModel (unbindAll's lock, CLuaFunction::Call's ScriptContext): nearest ancestor.
	for (RBX::Instance* ancestor = getParent(); ancestor; ancestor = ancestor->getParent())
	{
		if (RBX::DataModel* dataModel = dynamic_cast<RBX::DataModel*>(ancestor))
		{
			view->dataModel = RBX::shared_from(dataModel);
			break;
		}
	}

	window->attachViewBrowser(view);
	dhtmlWindows[view->id] = window;
	dhtmlViews[view->id] = view;

	window->setParent(this);   // askAddChild (00416e60) accepts only DHTMLWindow below the service
	dhtmlCreate(view->id);     // hidden embedded panel; Show() brings it up centered in the page
	if (width > 0 || height > 0)
		dhtmlResize(view->id, width, height);
	return window;
}

namespace RBX
{
	namespace Reflection
	{
		// The 2-arg BoundFuncDesc ctor the recovered units define in their own TUs
		// (AppLeaves2008DHTMLWindow.cpp:88-100, FunctionDescriptor::Security spelling as in the
		// browser reflection.h) - NewWindow's descriptor instantiates it here.
		template<typename Class, typename Function>
		BoundFuncDesc<Class, Function, 2>::BoundFuncDesc(
			typename BoundFuncDesc<Class, Function, 2>::FunctionSig function,
			const char* name,
			const char* arg1Name,
			const char* arg2Name,
			FunctionDescriptor::Security security)
			: FuncDesc<Class>(name, security),
			  function(function),
			  default1(),
			  default2()
		{
			declareSignature(arg1Name, arg2Name);
		}

		// The defaulted 2-arg ctor (declared only in the header): execute() converts the stored
		// defaults when an argument is omitted, so NewWindow() needs int defaults (a void Value
		// throws "Unable to cast to int").
		template<typename Class, typename Function>
		BoundFuncDesc<Class, Function, 2>::BoundFuncDesc(
			typename BoundFuncDesc<Class, Function, 2>::FunctionSig function,
			const char* name,
			const char* arg1Name,
			typename boost::function_traits<Function>::arg1_type default1,
			const char* arg2Name,
			typename boost::function_traits<Function>::arg2_type default2,
			FunctionDescriptor::Security security)
			: FuncDesc<Class>(name, security),
			  function(function),
			  default1(default1),
			  default2(default2)
		{
			declareSignature(arg1Name, arg2Name);
		}
	}

	// The service function the demo place uses; security matches the recovered DHTMLWindow
	// descriptors (NeedTrustedCaller). Registered on the descriptor NativeDhtmlDescriptorProviders
	// instantiates for HtmlService.
	// Defaults 0,0 (keep the panel size) because the DHTML Window Demo calls NewWindow() bare.
	static Reflection::BoundFuncDesc<DHTMLWindowService, boost::shared_ptr<Instance>(int, int), 2> func_NewWindow(
		&DHTMLWindowService::newWindow, "NewWindow", "width", 0, "height", 0,
		Reflection::FunctionDescriptor::NeedTrustedCaller);
}

// ----- page -> engine exports (called from RCDhtml in index.html via window.__mod) -----
extern "C" EMSCRIPTEN_KEEPALIVE void rc_dhtml_on_load(int id, const char* url)
{
	// Original: CLuaHtmlView::OnDocumentComplete raising DHTMLWindow's DocumentComplete(url) signal.
	try
	{
		if (boost::shared_ptr<DHTMLWindow> window = lockDhtmlWindow(id))
			browserRaiseDocumentComplete(window.get(), url ? url : "");
	}
	catch (std::exception& e)
	{
		printDhtmlWarning(e);
	}
}

extern "C" EMSCRIPTEN_KEEPALIVE void rc_dhtml_on_close(int id)
{
	// Title-bar X in the embedded chrome: the recovered Close() (setParent(NULL)) + panel stays hidden.
	try
	{
		if (boost::shared_ptr<DHTMLWindow> window = lockDhtmlWindow(id))
			window->close();
	}
	catch (std::exception& e)
	{
		printDhtmlWarning(e);
	}
}

extern "C" EMSCRIPTEN_KEEPALIVE void rc_dhtml_on_input(int id, const char* elementId, const char* value)
{
	// Binder::onChange 0042c000: the input element's value to every binding of that element.
	CLuaHtmlView* view = findDhtmlView(id);
	if (!view || !elementId || !value)
		return;
	try
	{
		RBX::Security::Impersonator impersonate(RBX::Security::GameScript);
		std::list<CLuaHtmlView::Binder>::iterator it = view->binders.begin();
		for (; it != view->binders.end(); ++it)
		{
			if (it->elementId == elementId)
				it->descriptor->setStringValue(it->instance.get(), value);
		}
	}
	catch (std::exception& e)
	{
		printDhtmlWarning(e);
	}
}

namespace
{
	// Minimal JSON-array parser for window.external.Call(...) args (strings/numbers/bools/null) -
	// the browser stand-in for CLuaFunction::Call's four VARIANTs.
	struct CallArg
	{
		enum Kind { NIL, STRING, NUMBER, BOOL } kind;
		std::string text;
		double number;
		bool boolean;
		CallArg() : kind(NIL), number(0), boolean(false) {}
	};

	bool parseCallArgs(const char* json, std::vector<CallArg>& out)
	{
		const char* p = json;
		while (*p == ' ' || *p == '\t' || *p == '\n' || *p == '\r') ++p;
		if (*p != '[')
			return false;
		++p;
		while (true)
		{
			while (*p == ' ' || *p == '\t' || *p == '\n' || *p == '\r' || *p == ',') ++p;
			if (*p == ']' || *p == '\0')
				return true;
			CallArg arg;
			if (*p == '"')
			{
				++p;
				while (*p && *p != '"')
				{
					if (*p == '\\' && p[1])
						++p;   // keep the escaped char verbatim (\" \\ \/ \n ... good enough for Call args)
					arg.text += *p++;
				}
				if (*p == '"')
					++p;
				arg.kind = CallArg::STRING;
			}
			else if (*p == 't' && p[1] == 'r')
			{
				arg.kind = CallArg::BOOL;
				arg.boolean = true;
				while (*p && (*p >= 'a' && *p <= 'z')) ++p;
			}
			else if (*p == 'f' && p[1] == 'a')
			{
				arg.kind = CallArg::BOOL;
				arg.boolean = false;
				while (*p && (*p >= 'a' && *p <= 'z')) ++p;
			}
			else if (*p == 'n')
			{
				while (*p && (*p >= 'a' && *p <= 'z')) ++p;
			}
			else
			{
				char* end = NULL;
				arg.number = strtod(p, &end);
				if (end == p)
					return false;
				p = end;
				arg.kind = CallArg::NUMBER;
			}
			out.push_back(arg);
		}
	}
}

extern "C" EMSCRIPTEN_KEEPALIVE void rc_dhtml_on_call(int id, const char* json)
{
	// CLuaFunction::Call 0042e0c0 without VARIANT: DataModel lock, ScriptContext::call, GameScript
	// impersonation (the recovered Call uses the stored identity; the browser view has none).
	CLuaHtmlView* view = findDhtmlView(id);
	if (!view || !view->callback || !view->dataModel || !json)
		return;
	try
	{
		std::vector<CallArg> parsed;
		if (!parseCallArgs(json, parsed))
			throw std::runtime_error("bad Call arguments");

		// LuaArgs::push(CComVariant) has no browser surface; ValueCollection is what ScriptContext::call takes.
		RBX::Reflection::ValueCollection args;
		for (size_t i = 0; i < parsed.size(); ++i)
		{
			switch (parsed[i].kind)
			{
			case CallArg::STRING: args.push_back(RBX::Reflection::Value(parsed[i].text)); break;
			case CallArg::NUMBER: args.push_back(RBX::Reflection::Value(parsed[i].number)); break;
			case CallArg::BOOL: args.push_back(RBX::Reflection::Value(parsed[i].boolean)); break;
			default: args.push_back(RBX::Reflection::Value()); break;
			}
		}

		std::auto_ptr<RBX::Reflection::ValueCollection> values;
		{
			RBX::DataModel::Lock lock(view->dataModel);
			RBX::ScriptContext* scriptContext =
				RBX::ServiceProvider::create<RBX::ScriptContext>(view->dataModel.get());
			RBX::Security::Impersonator impersonate(RBX::Security::GameScript);
			values = scriptContext->call(view->callback->function, args);
		}
		(void)values;   // the recovered Call returns the first result through VARIANT*; Call() in-page discards it
	}
	catch (std::exception& e)
	{
		if (RBX::StandardOut::singleton())
			RBX::StandardOut::singleton()->print(RBX::MESSAGE_WARNING, "CLuaFunction::Call failed, %s", e.what());
	}
}

// ----- registration: HtmlService creator (the AppUnit418_2008Creators run the browser compat strips) -----
// The Creator object itself (ctor/dtor/className/creator + getCreator()) is instantiated by the linked
// FactoryProductCreators2008Html.cpp; Creator::create()'s generic definition is the AppUnit418 one
// (repeated here so the explicit instantiation below sees it - template definitions merge at link).
namespace RBX
{
	template<typename Class, typename DerivedClass, const char* ClassName>
	boost::shared_ptr<Object> FactoryProduct<Class, DerivedClass, ClassName>::Creator::create() const
	{
		return Creatable<Instance>::create<Class>();
	}
}
template boost::shared_ptr<DHTMLWindowService> RBX::Creatable<RBX::Instance>::create<DHTMLWindowService>();
template boost::shared_ptr<DHTMLWindow> RBX::Creatable<RBX::Instance>::create<DHTMLWindow>();
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<DHTMLWindowService, RBX::Instance, sDHTMLWindowService>::Creator::create() const;

// Browser startup the 2008 InitInstance did (0044db7c initializeHtmlMarshaller, showAllowed from the
// "OverrideLockViewGamelayout" registry value): the browser has no registry and no UI thread, so
// Show() is allowed and the Marshaller posts run inline (patched AppLeaves2008Marshaller.cpp).
namespace
{
	const bool browserDhtmlReady = []() {
		DHTMLWindow::showAllowed = true;
		initializeHtmlMarshaller();
		return true;
	}();
}
