// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8xml/XmlSerializer.h"
#include "v8xml/XmlElement.h"
#include "util/TextureId.h"
#include "util/MeshId.h"
#include "reflection/reflection.h"
#include "util/Name.h"
#include "util/Utilities.h"
#include "util/Debug.h"

// 0057c810
bool XmlElement::isXsiNil() const
{
	const XmlAttribute* xsiNilAttribute = NULL;
	for (const XmlAttribute* attribute = attributes.firstChild(); attribute != NULL;
	    attribute = attribute->nextSibling())
	{
		if (&attribute->getTag() == &name_xsinil)
		{
			xsiNilAttribute = attribute;
			break;
		}
	}

	bool isXsiNil;
	return xsiNilAttribute && xsiNilAttribute->getValue(isXsiNil) && isXsiNil;
}

// 0057cf50 ?getHandleIndex@XmlWriter@@QAEHVInstanceHandle@RBX@@@Z
// handles.find 0057c8b0; on a miss the new index is handles.size() (+0x20) stored through operator[] 0057ce40.
int XmlWriter::getHandleIndex(RBX::InstanceHandle h)
{
	std::map<RBX::InstanceHandle, int>::iterator iter = handles.find(h);
	if (iter == handles.end())
	{
		int index = handles.size();
		handles[h] = index;
		return index;
	}

	return iter->second;
}

const RBX::Name& value_IDREF_null = RBX::Name::declare("null", 1);                                           // 007f37c0
const RBX::Name& value_IDREF_nil = RBX::Name::declare("nil", 2);                                             // 007f37e0
const RBX::Name& name_referent = RBX::Name::declare("referent", 7);                                          // 007f3880
const RBX::Name& name_name = RBX::Name::declare("name", 14);                                                 // 007f3940
const RBX::Name& tag_xmlnsxsi = RBX::Name::declare("xmlns:xsi", 5);                                          // 007f3840
const RBX::Name& tag_roblox = RBX::Name::declare("roblox", 9);                                               // 007f38a0
const RBX::Name& tag_version = RBX::Name::declare("version", 10);                                            // 007f38c0
const RBX::Name& tag_External = RBX::Name::declare("External", 11);                                          // 007f38e0
const RBX::Name& tag_class = RBX::Name::declare("class", 38);                                                // 007f3b60
const RBX::Name& tag_Item = RBX::Name::declare("Item", 39);                                                  // 007f3b80
const RBX::Name& tag_Properties = RBX::Name::declare("Properties", 40);                                      // 007f3ba0
const RBX::Name& tag_xsinoNamespaceSchemaLocation = RBX::Name::declare("xsi:noNamespaceSchemaLocation", 49); // 007f3c40

bool XmlNameValuePair::isValueEqual(const RBX::Name* value) const
{
	switch (valueType)
	{
	case STRING: {
		const std::string& text = *stringValue;

		return value->name.compare(text) == 0;
	}
	case NAME:
		return value == nameValue;
	default:
		return false;
	}
}

bool XmlNameValuePair::getValue(std::string& value) const
{
	if (valueType == STRING)
	{
		value = *stringValue;
		return true;
	}

	return false;
}

bool XmlNameValuePair::getValue(const RBX::Name*& value) const
{
	if (valueType == NAME)
	{
		value = nameValue;
		return true;
	}

	if (valueType == STRING)
	{
		value = &RBX::Name::declare(stringValue->c_str(), -1);

		XmlNameValuePair* self = const_cast<XmlNameValuePair*>(this);

		self->clearValue();

		self->nameValue = value;
		self->valueType = NAME;

		return true;
	}

	return false;
}

bool XmlNameValuePair::getValue(int& value) const
{
	if (valueType == INT)
	{
		value = intValue;
		return true;
	}

	if (valueType == STRING && RBX::StringConverter<int>::convertToValue(*stringValue, value))
	{
		XmlNameValuePair* self = const_cast<XmlNameValuePair*>(this);

		self->clearValue();

		self->intValue = value;
		self->valueType = INT;

		return true;
	}

	return false;
}

// 0057c670 (registry func_0057c670; after getValue(float&) 0057c610, caller 0056e760): the DOUBLE (9) read, the FLOAT
// (7) widening and the STRING parse (StringConverter<double>::convertToValue 005be680) share one clearValue 0057c2d0 /
// store-double tail (0057c6b7).
bool XmlNameValuePair::getValue(double& value) const
{
	if (valueType == DOUBLE)
	{
		value = doubleValue;
		return true;
	}

	if (valueType == FLOAT)
	{
		value = floatValue;
		clearValue();
		doubleValue = value;
		valueType = DOUBLE;
		return true;
	}

	if (valueType == STRING && RBX::StringConverter<double>::convertToValue(*stringValue, value))
	{
		clearValue();
		doubleValue = value;
		valueType = DOUBLE;
		return true;
	}

	return false;
}

void XmlNameValuePair::clearValue() const
{
	switch (valueType)
	{
	case STRING:
		delete stringValue;
		break;
	case CONTENTID:
		delete contentIdValue;
		break;
	case HANDLE:
		delete handleValue;
		break;
	}

	valueType = NONE;
}

const XmlElement* XmlElement::findFirstChildByTag(const RBX::Name& _tag) const
{
	for (const XmlElement* child = firstChild(); child != NULL; child = child->nextSibling())
	{
		if (&child->getTag() == &_tag)
		{
			return child;
		}
	}

	return NULL;
}

const XmlElement* XmlElement::findNextChildWithSameTag(const XmlElement* node) const
{
	for (const XmlElement* next = node->nextSibling(); next != NULL; next = next->nextSibling())
	{
		if (&next->getTag() == &node->getTag())
		{
			return next;
		}
	}

	return NULL;
}

const XmlAttribute* XmlElement::findAttribute(const RBX::Name& name) const
{
	for (const XmlAttribute* attribute = attributes.firstChild(); attribute != NULL;
	    attribute = attribute->nextSibling())
	{
		if (&attribute->getTag() == &name)
		{
			return attribute;
		}
	}

	return NULL;
}

XmlAttribute* XmlElement::findAttribute(const RBX::Name& name)
{
	for (XmlAttribute* attribute = attributes.firstChild(); attribute != NULL; attribute = attribute->nextSibling())
	{
		if (&attribute->getTag() == &name)
		{
			return attribute;
		}
	}

	return NULL;
}

// 0057c1f0 ??$isValueType@VContentId@RBX@@@XmlNameValuePair@@QBE_NXZ (registry; callers 0058ecd6 / 0058f29e in the
// XmlSerializer ContentId read path, AppUnit58CXmlSerializer.cpp): valueType (+4) == CONTENTID (3).
template<>
bool XmlNameValuePair::isValueType<RBX::ContentId>() const
{
	return valueType == CONTENTID;
}

namespace RBX
{
	namespace Reflection
	{
		// 00615640 (vtable 008312e0 slot 10)
		template<>
		void TypedPropertyDescriptor<ContentId>::writeValue(const DescribedBase* instance, XmlElement* element) const
		{
			// The explicit ContentId(...) keeps the by-value copy the exe makes (passing getValue()'s prvalue directly elides it).
			element->setValue(ContentId(getValue(instance)));
		}

		// 00615640 (vtable 00833318 slot 10)
		template<>
		void TypedPropertyDescriptor<MeshId>::writeValue(const DescribedBase* instance, XmlElement* element) const
		{
			element->setValue(getValue(instance));
		}

		// 00615640 (vtable 00832494 slot 10)
		template<>
		void TypedPropertyDescriptor<TextureId>::writeValue(const DescribedBase* instance, XmlElement* element) const
		{
			element->setValue(getValue(instance));
		}

	}
}

std::string XmlNameValuePair::toString(XmlWriter* writer) const
{
	switch (valueType)
	{
	case NONE:
		return "";
	case BOOL:
		return RBX::StringConverter<bool>::convertToString(boolValue);
	case INT:
		return RBX::StringConverter<int>::convertToString(intValue);
	case UINT:
		return RBX::StringConverter<unsigned>::convertToString(uintValue);
	case FLOAT:
		return RBX::StringConverter<float>::convertToString(floatValue);
	// 9: double (table entry 0057d0de, converter 005bdf70); XmlElement.h does not name it yet.
	case static_cast<ValueType>(9):
		return RBX::StringConverter<double>::convertToString(*reinterpret_cast<const double*>(&floatValue));
	case NAME:
		return nameValue->toString();
	case HANDLE:
		if (!handleValue->getTarget())
		{
			return value_IDREF_null.name;
		}
		else
		{
			int index = writer->getHandleIndex(*handleValue);

			char buffer[32];
			sprintf(buffer, "RBX%d", index);
			return buffer;
		}
	case STRING:
		return *stringValue;
	case CONTENTID:
		return contentIdValue->toString();
	default:
		RBXASSERT(0);
		return "";
	}
}

// 0057c3d0 ?getValue@XmlNameValuePair@@QBE_NAAVContentId@RBX@@@Z
// STRING path: temporary ContentId(const std::string&) 00615440, assign, clearValue 0057c2d0, new ContentId copy (0x20).
bool XmlNameValuePair::getValue(RBX::ContentId& value) const
{
	if (valueType == CONTENTID)
	{
		value = *contentIdValue;
		return true;
	}

	if (valueType == STRING)
	{
		value = RBX::ContentId(*stringValue);
		clearValue();
		contentIdValue = new RBX::ContentId(value);
		valueType = CONTENTID;
		return true;
	}

	return false;
}

// getValue(int&) 0057c4f0 is defined in XmlElement.cpp; not repeated here.

// 0057c550 ?getValue@XmlNameValuePair@@QBE_NAAI@Z  (StringConverter<unsigned>::convertToValue 005be610)
bool XmlNameValuePair::getValue(unsigned& value) const
{
	if (valueType == UINT)
	{
		value = uintValue;
		return true;
	}

	if (valueType == STRING)
	{
		if (RBX::StringConverter<unsigned>::convertToValue(*stringValue, value))
		{
			clearValue();
			uintValue = value;
			valueType = UINT;
			return true;
		}
	}

	return false;
}

// 0057c5b0 ?getValue@XmlNameValuePair@@QBE_NAA_N@Z  (StringConverter<bool>::convertToValue 005bde60)
bool XmlNameValuePair::getValue(bool& value) const
{
	if (valueType == BOOL)
	{
		value = boolValue;
		return true;
	}

	if (valueType == STRING)
	{
		if (RBX::StringConverter<bool>::convertToValue(*stringValue, value))
		{
			clearValue();
			boolValue = value;
			valueType = BOOL;
			return true;
		}
	}

	return false;
}

// 0057c610 ?getValue@XmlNameValuePair@@QBE_NAAM@Z  (StringConverter<float>::convertToValue 005be790)
bool XmlNameValuePair::getValue(float& value) const
{
	if (valueType == FLOAT)
	{
		value = floatValue;
		return true;
	}

	if (valueType == STRING)
	{
		if (RBX::StringConverter<float>::convertToValue(*stringValue, value))
		{
			clearValue();
			floatValue = value;
			valueType = FLOAT;
			return true;
		}
	}

	return false;
}

// 0057c6e0 ?getValue@XmlNameValuePair@@QBE_NAAVInstanceHandle@RBX@@@Z
// Three separate new InstanceHandle(NULL) sites (EH states 0/1/2): NAME == value_IDREF_null (pointer compare),
// STRING equal to value_IDREF_null's text (string::compare), STRING == "" (operator==(string, const char*)).
bool XmlNameValuePair::getValue(RBX::InstanceHandle& value) const
{
	if (valueType == NAME && *nameValue == value_IDREF_null)
	{
		clearValue();
		handleValue = new RBX::InstanceHandle(NULL);
		valueType = HANDLE;
	}
	else if (valueType == STRING && value_IDREF_null == *stringValue)
	{
		clearValue();
		handleValue = new RBX::InstanceHandle(NULL);
		valueType = HANDLE;
	}
	else if (valueType == STRING && *stringValue == "")
	{
		clearValue();
		handleValue = new RBX::InstanceHandle(NULL);
		valueType = HANDLE;
	}

	if (valueType == HANDLE)
	{
		value = *handleValue;
		return true;
	}

	return false;
}

// 00591c60 ?replaceHandles@XmlNameValuePair@@QAEXABV?$map@PAVInstance@RBX@@VInstanceHandle@2@...@std@@@Z
// Only a HANDLE value is remapped: getTarget() (004915b0, temporary shared_ptr) keys map::find (00591bd0); a hit
// assigns the mapped InstanceHandle (inline operator=, shared_count assign 004025b0).
void XmlNameValuePair::replaceHandles(const std::map<RBX::Instance*, RBX::InstanceHandle>& handles)
{
	if (valueType == HANDLE)
	{
		std::map<RBX::Instance*, RBX::InstanceHandle>::const_iterator iter =
		    handles.find(handleValue->getTarget().get());
		if (iter != handles.end())
			*handleValue = iter->second;
	}
}
