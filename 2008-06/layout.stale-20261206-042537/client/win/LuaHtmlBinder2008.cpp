// =============================================================================
// DHTMLWindow__LuaHtmlBinder2008.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/win/DHTMLWindow__LuaHtmlBinder2008.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "LuaHtmlBinder2008/LuaHtmlBinder2008.h"
#include "AppLeaves2008/DHTMLWindowService2008.h"
#include "security/SecurityContext.h"
#include <algorithm>
#include <stdexcept>
#include <boost/bind.hpp>
#include <G3D/format.h>
#include "v8datamodel/DataModel.h"

namespace {
bool ignoreChange()
{
    return true;
}
}

CLuaHtmlView::Binder::PropBinding::PropBinding(boost::shared_ptr<RBX::Instance> instance,
                                               const RBX::Reflection::PropertyDescriptor& descriptor, Binder* binder)
    : instance(instance), descriptor(&descriptor)
{
#ifdef NATIVE_LUAHTMLBINDER2008_PENDING
    connection = RBX::Instance::event_propertyChanged.connect(
        instance.get(), boost::bind(&Binder::onPropertyChanged, _1, boost::cref(descriptor), binder), 10);
#endif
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

CLuaHtmlView::Binder::~Binder()
{
    handler->handler = &ignoreChange;
    CComQIPtr<IHTMLElement2> element2(element);
    element2->detachEvent(CComBSTR("onchange"), handler);
}

void CLuaHtmlView::Binder::bind(boost::shared_ptr<RBX::Instance> instance,
                                const RBX::Reflection::PropertyDescriptor& descriptor)
{
    bindings.push_back(boost::shared_ptr<PropBinding>(new PropBinding(instance, descriptor, this)));
    updateElement();
}

bool CLuaHtmlView::Binder::onChange()
{
    CComBSTR value;
    element->get_value(&value);
    std::string text((LPCSTR)CStringA(value));
    std::for_each(bindings.begin(), bindings.end(), boost::bind(&PropBinding::setValue, _1, &text));
    return true;
}

void CLuaHtmlView::Binder::requestUpdate()
{
    if (!updatePending)
    {
        htmlMarshaller->post(boost::bind(&Binder::updateElement, shared_from_this()));
        updatePending = true;
    }
}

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

void CLuaHtmlView::unbindAll()
{
    RBX::DataModel::Lock lock(dataModel);
    binders.clear();
}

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
