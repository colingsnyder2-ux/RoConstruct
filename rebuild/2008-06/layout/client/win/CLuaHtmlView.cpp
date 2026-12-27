// CLuaHtmlView.cpp
// HTML view that binds page input elements to instance properties in both directions.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/variants/mfc-noinline-pcxstr /I{headers}/variants/std-noinline-string /I{headers}/variants/boost-function-pod-vtable
#include "LuaHtmlBinder2008/LuaHtmlBinder2008.h"
#include "AppLeaves2008/DHTMLWindowService2008.h"
#include "v8datamodel/DataModel.h"

namespace
{
	// 00565950
	bool ignoreChange()
	{
		return true;
	}
}

CLuaHtmlView::Binder::PropBinding::PropBinding(
    boost::shared_ptr<RBX::Instance> instance, const RBX::Reflection::PropertyDescriptor& descriptor, Binder* binder)
    : instance(instance),
      descriptor(&descriptor)
{
	// 0042c630: slot 0042b9a0, SignalDesc connect 0042b680 with group 10,
	// scoped_connection assignment 00595540.
}

std::string CLuaHtmlView::Binder::PropBinding::getValue() const
{
	RBX::Security::Impersonator impersonate(RBX::Security::GameScript);
	return descriptor->getStringValue(instance.get());
}

void CLuaHtmlView::Binder::PropBinding::setValue(const std::string* value)
{
	RBX::Security::Impersonator impersonate(RBX::Security::GameScript);
	descriptor->setStringValue(instance.get(), *value);
}

// Hooks the input element's change event.
CLuaHtmlView::Binder::Binder(IHTMLInputElement* element) : updatePending(false), element(element)
{
	handler = new EventHandler(boost::bind(&Binder::onChange, this));
	CComQIPtr<IHTMLElement2> element2(element);
	VARIANT_BOOL result;
	HRESULT hr = element2->attachEvent(CComBSTR("onchange"), handler, &result);
	if (hr != S_OK)
		throw std::runtime_error("attachEvent failed");
	if (!result)
		throw std::runtime_error("attachEvent failed");
}

// Disconnects the change handler.
CLuaHtmlView::Binder::~Binder()
{
	handler->handler = &ignoreChange;
	CComQIPtr<IHTMLElement2> element2(element);
	element2->detachEvent(CComBSTR("onchange"), handler);
}

void CLuaHtmlView::Binder::bind(
    boost::shared_ptr<RBX::Instance> instance, const RBX::Reflection::PropertyDescriptor& descriptor)
{
	bindings.push_back(boost::shared_ptr<PropBinding>(new PropBinding(instance, descriptor, this)));
	updateElement();
}

// Writes the element's new value into every bound property.
bool CLuaHtmlView::Binder::onChange()
{
	CComBSTR value;
	element->get_value(&value);
	std::string text((LPCSTR)CStringA(value));
	std::for_each(bindings.begin(), bindings.end(), boost::bind(&PropBinding::setValue, _1, &text));
	return true;
}

// Posts one element refresh to the UI thread if none is pending.
void CLuaHtmlView::Binder::requestUpdate()
{
	if (!updatePending)
	{
		htmlMarshaller->post(boost::bind(&Binder::updateElement, shared_from_this()));
		updatePending = true;
	}
}

// Shows the bound properties' common value in the element, or blank if they differ.
void CLuaHtmlView::Binder::updateElement()
{
	updatePending = false;
	std::string text;
	std::list<boost::shared_ptr<PropBinding> >::const_iterator it = bindings.begin(), end = bindings.end();
	if (it != end)
	{
		text = (*it)->getValue();
		++it;
	}
	for (; it != end; ++it)
	{
		if (text != (*it)->getValue())
		{
			text.clear();
			break;
		}
	}
	element->put_value(CComBSTR(text.c_str()));
}

void CLuaHtmlView::Binder::onPropertyChanged(const RBX::Reflection::PropertyDescriptor* changed,
    const RBX::Reflection::PropertyDescriptor& descriptor, Binder* binder)
{
	if (changed == &descriptor)
		binder->requestUpdate();
}

// Replaces the inner HTML of the loaded page's body.
// 0042ae50
void CLuaHtmlView::setBody(const char* html)
{
	CComQIPtr<IHTMLDocument2> document(GetHtmlDocument());
	if (!document)
		throw std::runtime_error("The HtmlDocument is not loaded");
	CComPtr<IHTMLElement> body;
	document->get_body(&body);
	if (!body)
		throw std::runtime_error("The HtmlDocument does not contain a body");
	body->put_innerHTML(CComBSTR(html));
}

// 0042b5f0
void CLuaHtmlView::unbindAll()
{
	RBX::DataModel::Lock lock(dataModel);
	binders.clear();
}

// shared `return false` tail, HRESULT hr locals). Rejected earlier: early-return chain (540 B), `!= S_OK`
// return false / return true (547 B), one combined && condition (467 B).
bool CLuaHtmlView::isSameObject(IUnknown* first, IUnknown* second)
{
	CComPtr<IUnknown> firstUnknown;
	CComPtr<IUnknown> secondUnknown;
	CComPtr<IObjectIdentity> identity;
	if (first == second)
		return true;
	if (first != NULL && second != NULL)
	{
		first->QueryInterface(IID_IUnknown, (void**)&firstUnknown);
		second->QueryInterface(IID_IUnknown, (void**)&secondUnknown);
		if (firstUnknown == secondUnknown)
			return true;
		if (firstUnknown != NULL && secondUnknown != NULL)
		{
			HRESULT hr = firstUnknown->QueryInterface(IID_IObjectIdentity, (void**)&identity);
			if (SUCCEEDED(hr) && identity != NULL)
			{
				hr = identity->IsEqualObject(secondUnknown);
				if (hr == S_OK)
					return true;
			}
		}
	}
	return false;
}

// Binds an instance property to a named element on the page.
void CLuaHtmlView::bindElement(boost::shared_ptr<RBX::Instance> object,
    const RBX::Reflection::PropertyDescriptor& property, const char* htmlElementId)
{
	CComQIPtr<IHTMLDocument2> document = GetHtmlDocument();
	if (!document)
		throw std::runtime_error("The HtmlDocument is not loaded");

	CComPtr<IHTMLElementCollection> all;
	document->get_all(&all);

	CComPtr<IDispatch> dispatch;
	all->item(CComVariant(htmlElementId), CComVariant(), &dispatch);
	if (!dispatch)
		throw std::runtime_error(G3D::format("%s not found", htmlElementId));

	CComQIPtr<IHTMLInputElement> input(dispatch);
	if (!input)
		throw std::runtime_error(G3D::format("%s is not an input element", htmlElementId));

	Binder* binder = NULL;
	std::list<boost::shared_ptr<Binder> >::iterator iter = binders.begin();
	std::list<boost::shared_ptr<Binder> >::iterator end = binders.end();
	while (iter != end)
	{
		if (isSameObject((*iter)->element.p, input.p))
		{
			binder = (*iter).get();
			break;
		}
		++iter;
	}

	if (binder == NULL)
	{
		RBX::DataModel::Lock lock(dataModel);
		binder = new Binder(input);
		binders.push_back(boost::shared_ptr<Binder>(binder));
	}

	binder->bind(object, property);
}

EventHandler::EventHandler(boost::function0<bool> handler) : handler(handler), refCount(0) {}

// 0042adb0: IID_IUnknown then IID_IDispatch through the out-of-line guiddef.h IsEqualGUID (0042ad40).
STDMETHODIMP EventHandler::QueryInterface(REFIID riid, void** ppvObject)
{
	HRESULT hr = S_OK;
	*ppvObject = NULL;
	if (IsEqualGUID(riid, IID_IUnknown))
		*ppvObject = this;
	else if (IsEqualGUID(riid, IID_IDispatch))
		*ppvObject = this;
	else
		hr = E_NOINTERFACE;
	if (SUCCEEDED(hr))
		AddRef();
	return hr;
}

STDMETHODIMP_(ULONG) EventHandler::AddRef()
{
	return ++refCount;
}

// Releases a COM reference and deletes the handler at zero.
STDMETHODIMP_(ULONG) EventHandler::Release()
{
	if (--refCount == 0)
	{
		delete this;
		return 0;
	}
	return refCount;
}

STDMETHODIMP EventHandler::GetTypeInfoCount(UINT* pctinfo)
{
	*pctinfo = 0;
	return S_OK;
}

STDMETHODIMP EventHandler::GetTypeInfo(UINT, LCID, ITypeInfo**)
{
	return DISP_E_BADINDEX;
}

STDMETHODIMP EventHandler::GetIDsOfNames(REFIID, LPOLESTR*, UINT, LCID, DISPID*)
{
	return DISP_E_UNKNOWNNAME;
}

// 0042b130 (+ catch funclet 0042b191): VT_BOOL result 1/0 (setne), returns 1 (S_FALSE) on success and E_FAIL after
// reporting a std::exception as MESSAGE_WARNING.
STDMETHODIMP EventHandler::Invoke(DISPID, REFIID, LCID, WORD, DISPPARAMS*, VARIANT* pVarResult, EXCEPINFO*, UINT*)
{
	pVarResult->vt = VT_BOOL;
	try
	{
		pVarResult->boolVal = handler() ? 1 : 0;
		return S_FALSE;
	}
	catch (std::exception& e)
	{
		RBX::StandardOut::singleton()->print(RBX::MESSAGE_WARNING, e);
		return E_FAIL;
	}
}
