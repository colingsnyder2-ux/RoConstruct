// XmlElement.cpp
// XML element tree and typed name-value pairs that convert from text on demand.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8xml/XmlSerializer.h"
#include "util/TextureId.h"
#include "util/MeshId.h"

// Returns true if the element has an xsi:nil attribute set.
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

// Returns the index for an instance handle, assigning the next one if it is new.
// 0057cf50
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

const RBX::Name& value_IDREF_null = RBX::Name::declare("null", 1); // 007f37c0
const RBX::Name& value_IDREF_nil = RBX::Name::declare("nil", 2); // 007f37e0
const RBX::Name& name_xsinil = RBX::Name::declare("xsi:nil", 3); // 007f3800
const RBX::Name& tag_xmlnsxsi = RBX::Name::declare("xmlns:xsi", 5); // 007f3840
const RBX::Name& name_referent = RBX::Name::declare("referent", 7); // 007f3880
const RBX::Name& tag_roblox = RBX::Name::declare("roblox", 9); // 007f38a0
const RBX::Name& tag_version = RBX::Name::declare("version", 10); // 007f38c0
const RBX::Name& tag_External = RBX::Name::declare("External", 11); // 007f38e0
const RBX::Name& name_name = RBX::Name::declare("name", 14); // 007f3940
const RBX::Name& tag_X = RBX::Name::declare("X", 23); // 007f3980
const RBX::Name& tag_Y = RBX::Name::declare("Y", 24); // 007f39a0
const RBX::Name& tag_Z = RBX::Name::declare("Z", 25); // 007f39c0
const RBX::Name& tag_R00 = RBX::Name::declare("R00", 26); // 007f39e0
const RBX::Name& tag_R01 = RBX::Name::declare("R01", 27); // 007f3a00
const RBX::Name& tag_R02 = RBX::Name::declare("R02", 28); // 007f3a20
const RBX::Name& tag_R10 = RBX::Name::declare("R10", 29); // 007f3a40
const RBX::Name& tag_R11 = RBX::Name::declare("R11", 30); // 007f3a60
const RBX::Name& tag_R12 = RBX::Name::declare("R12", 31); // 007f3a80
const RBX::Name& tag_R20 = RBX::Name::declare("R20", 32); // 007f3aa0
const RBX::Name& tag_R21 = RBX::Name::declare("R21", 33); // 007f3ac0
const RBX::Name& tag_R22 = RBX::Name::declare("R22", 34); // 007f3ae0
const RBX::Name& tag_R = RBX::Name::declare("R", 35); // 007f3b00
const RBX::Name& tag_G = RBX::Name::declare("G", 36); // 007f3b20
const RBX::Name& tag_B = RBX::Name::declare("B", 37); // 007f3b40
const RBX::Name& tag_class = RBX::Name::declare("class", 38); // 007f3b60
const RBX::Name& tag_Item = RBX::Name::declare("Item", 39); // 007f3b80
const RBX::Name& tag_Properties = RBX::Name::declare("Properties", 40); // 007f3ba0
const RBX::Name& tag_hash = RBX::Name::declare("hash", 45); // 007f3be0
const RBX::Name& tag_null = RBX::Name::declare("null", 1); // 007f3c00
const RBX::Name& tag_mimeType = RBX::Name::declare("mimeType", 48); // 007f3c20
const RBX::Name& tag_xsinoNamespaceSchemaLocation = RBX::Name::declare("xsi:noNamespaceSchemaLocation", 49); // 007f3c40

// True if the stored name or string equals the given name.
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

// Gets the value if it is stored as a string.
bool XmlNameValuePair::getValue(std::string& value) const
{
	if (valueType == STRING)
	{
		value = *stringValue;
		return true;
	}

	return false;
}

// Gets the value as a name, converting and caching a string.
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

// Gets the value as an integer, converting and caching a string.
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

// Reads the value as a double, converting and caching from float or string.
// 0057c670: reads a DOUBLE.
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

// Frees whatever the current value type owns.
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

// Returns the first child with a tag, or null.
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

// Returns the next sibling with the same tag, or null.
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

// Returns the attribute with a tag, or null.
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

// Returns the attribute with a tag as a modifiable pointer, or null.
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

template<>
bool XmlNameValuePair::isValueType<std::string>() const
{
	return valueType == STRING;
}

// 0057c1f0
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

// Converts the stored value of any type to text.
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

// Reads the value as a content id, converting from a string if needed.
// 0057c3d0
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

// Reads the value as an unsigned integer, converting from a string if needed.
// 0057c550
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

// Reads the value as a bool, converting from a string if needed.
// 0057c5b0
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

// Reads the value as a float, converting from a string if needed.
// 0057c610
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

// Reads the value as an instance handle, treating the null reference text as empty.
// 0057c6e0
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

// Swaps a handle value for its mapped replacement, if there is one.
// 00591c60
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

// 0058fff0
XmlWriter::XmlWriter(std::ostream& stream) : stream(stream) {}
