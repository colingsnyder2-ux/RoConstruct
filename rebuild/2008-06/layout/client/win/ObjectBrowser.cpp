// =============================================================================
// ObjectBrowser.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/win/ObjectBrowser.cpp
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

#include "CDeclarationView.h"
#include "reflection/function.h"
#include "reflection/property.h"
#include "reflection/signal.h"
#include "reflection/enumconverter.h"
#include "reflection/Metadata.h"
#include <G3D/format.h>
#include <boost/bind.hpp>
#include <boost/ref.hpp>
#include <algorithm>
#include <string>

IMPLEMENT_DYNCREATE(CDeclarationView, CHtmlView)

BEGIN_MESSAGE_MAP(CDeclarationView, CHtmlView)
END_MESSAGE_MAP()

CDeclarationView::CDeclarationView()
{
}

CDeclarationView::~CDeclarationView()
{
}

void CDeclarationView::OnInitialUpdate()
{
    CHtmlView::OnInitialUpdate();
    LoadFromResource(0xd2);
}

void CDeclarationView::setContent(const RBX::Reflection::Metadata::Item* item, const char* declarationText,
                                  const char* ownerName)
{
    if (declaration)
        declaration->put_innerHTML(CComBSTR(declarationText ? declarationText : ""));
    if (ownerDiv) {
        CComPtr<IHTMLStyle> style;
        ownerDiv->get_style(&style);
        style->put_display(ownerName ? CComBSTR("block") : CComBSTR("none"));
        owner->put_innerHTML(CComBSTR(ownerName));
    }
    if (summaryDiv) {
        CString summaryText(item ? item->unknown_134.c_str() : "");
        CComPtr<IHTMLStyle> style;
        summaryDiv->get_style(&style);
        style->put_display(!summaryText.IsEmpty() ? CComBSTR("block") : CComBSTR("none"));
        if (!summaryText.IsEmpty())
            summary->put_innerHTML(CComBSTR(summaryText));
    }
    if (deprecatedElement) {
        CComPtr<IHTMLStyle> style;
        deprecatedElement->get_style(&style);
        style->put_display(item && item->unknown_131 ? CComBSTR("block") : CComBSTR("none"));
    }
    if (preliminaryElement) {
        CComPtr<IHTMLStyle> style;
        preliminaryElement->get_style(&style);
        style->put_display(item && item->unknown_132 ? CComBSTR("block") : CComBSTR("none"));
    }
}

void CDeclarationView::OnDocumentComplete(LPCTSTR url)
{
    document = GetHtmlDocument();
    if (document) {
        CComPtr<IHTMLElementCollection> all;
        document->get_all(&all);
        CComPtr<IDispatch> element;
        all->item(CComVariant("Declaration"), CComVariant(), &element);
        declaration = element;
        element.Release();
        all->item(CComVariant("OwnerDiv"), CComVariant(), &element);
        ownerDiv = element;
        element.Release();
        all->item(CComVariant("Owner"), CComVariant(), &element);
        owner = element;
        element.Release();
        all->item(CComVariant("DeprecatedElement"), CComVariant(), &element);
        deprecatedElement = element;
        element.Release();
        all->item(CComVariant("PreliminaryElement"), CComVariant(), &element);
        preliminaryElement = element;
        element.Release();
        all->item(CComVariant("SummaryDiv"), CComVariant(), &element);
        summaryDiv = element;
        element.Release();
        all->item(CComVariant("Summary"), CComVariant(), &element);
        summary = element;
    } else {
        declaration.Release();
        ownerDiv.Release();
        owner.Release();
        summaryDiv.Release();
        summary.Release();
        deprecatedElement.Release();
        preliminaryElement.Release();
    }
    setContent(NULL, NULL, NULL);
}

// 00434f20: Value::get<std::string>() const, the COMDAT instance this unit's appendArgument calls (004355e3; the
// string TypedPropertyDescriptor::setVariant 00443ba0 calls it too). Compares the stored Type's type_info with
// typeid(std::string) (0092bef8), returns the out-of-line any_cast<const std::string&> 00434470 copy, else
// convert<std::string>() 0056f0b0 on a copy. INFERRED: reflection/type.h only declares get<T>; this is the same
// template body as Inferred_0056f0b0.cpp's other instances, defined here so the instance is emitted in its unit.
namespace RBX { namespace Reflection {
template<class T> T Value::get() const
{
    if (isType<T>())
        return boost::any_cast<const T&>(value);
    Value copy(*this);
    return copy.convert<T>();
}
} }

// Original 00435550: appends "type name" (and " = default" when the default value has the argument's type)
// for one argument, comma-separated.
static void appendArgument(int& count, std::string& text, const RBX::Reflection::SignatureDescriptor::Item& argument)
{
    if (count > 0)
        text += ", ";
    text += argument.type->name.c_str();
    text += " ";
    text += argument.name->c_str();
    if (argument.defaultValue.type() == *argument.type) {
        text += " = ";
        text += argument.defaultValue.get<std::string>();
    }
    ++count;
}

// Original 00435860 (1048 B). 2026-11-13 lf02: the target calls the MSVCP90 c_str import (00435a7c, 00435b80), so this
// unit now takes /I{headers}/std-noinline-string (1079 -> 1064 B; the unit's other exact bodies are unchanged).
// 2026-11-19 xi06: the signal branch reads SignalDescriptor::signature inline through the SignalSignature accessor
// below (header proposal: inline getSignature in core reflection/signal.h, as FunctionDescriptor has in function.h),
// and the enum branch formats EnumDescriptor::Item::value (+0xc); relocation-masked compare is IDENTICAL.
namespace {
// INFERRED: the original reads SignalDescriptor::signature inline (00435ad5..00435b10: [esi + 0x2c] / [esi + 0x18]),
// i.e. an inline getSignature() like FunctionDescriptor's in function.h. Core reflection/signal.h declares it out of
// line (proposal: "const SignatureDescriptor& getSignature() const { return signature; }"); until then this unit
// reads the protected member through a derived-class accessor, which compiles to the same inline load.
struct SignalSignature : RBX::Reflection::SignalDescriptor {
    static const RBX::Reflection::SignatureDescriptor& of(const RBX::Reflection::SignalDescriptor* signal)
    {
        return static_cast<const SignalSignature*>(signal)->signature;
    }
};
}

void CDeclarationView::showDescriptor(const RBX::Reflection::Descriptor* descriptor)
{
    using namespace RBX::Reflection;
    if (!descriptor) {
        setContent(NULL, NULL, NULL);
        return;
    }
    std::string text;
    const ClassDescriptor* ownerClass = NULL;
    RBX::Reflection::Metadata::Item* item = NULL;
    if (const FunctionDescriptor* function = dynamic_cast<const FunctionDescriptor*>(descriptor)) {
        text = function->getSignature().resultType->name.toString();
        text += " ";
        text += function->name.toString();
        text += "(";
        int count = 0;
        std::for_each(function->getSignature().arguments.begin(), function->getSignature().arguments.end(),
                      boost::bind(&appendArgument, boost::ref(count), boost::ref(text), _1));
        text += ")";
        ownerClass = &function->owner;
        item = RBX::Metadata::Reflection::singleton()->lookup(*function);
    } else if (const PropertyDescriptor* property = dynamic_cast<const PropertyDescriptor*>(descriptor)) {
        text = property->type.name.toString();
        text += " ";
        text += property->name.toString();
        ownerClass = &property->owner;
        item = RBX::Metadata::Reflection::singleton()->lookup(*property);
    } else if (const SignalDescriptor* signal = dynamic_cast<const SignalDescriptor*>(descriptor)) {
        text = "event ";
        text += signal->name.toString();
        text += "(";
        int count = 0;
        std::for_each(SignalSignature::of(signal).arguments.begin(), SignalSignature::of(signal).arguments.end(),
                      boost::bind(&appendArgument, boost::ref(count), boost::ref(text), _1));
        text += ")";
        ownerClass = &signal->owner;
        item = RBX::Metadata::Reflection::singleton()->lookup(*signal);
    } else if (const EnumDescriptor::Item* enumItem = dynamic_cast<const EnumDescriptor::Item*>(descriptor)) {
        // 00435b86 reads +0xc: EnumDescriptor::Item::value in the native enumconverter.h layout (index is +0x10).
        text = G3D::format("%d: %s", enumItem->value, enumItem->name.c_str());
    } else if (const ClassDescriptor* classDescriptor = dynamic_cast<const ClassDescriptor*>(descriptor)) {
        text = classDescriptor->name.toString();
        item = RBX::Metadata::Reflection::singleton()->lookup(*classDescriptor, false);
    } else {
        text = descriptor->name.toString();
    }
    setContent(item, text.c_str(), ownerClass ? ownerClass->name.c_str() : NULL);
}

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class ATL::CComPtrBase<IHTMLStyle>;

#include "reflection/type.h"

