// =============================================================================
// XmlElement.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8xml/XmlElement.cpp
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

#include "v8xml/XmlSerializer.h"

bool XmlElement::isXsiNil() const
{
	const XmlAttribute* xsiNilAttribute = NULL;
	for (const XmlAttribute* attribute = attributes.firstChild(); attribute != NULL; attribute = attribute->nextSibling())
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

#include "v8xml/XmlElement.h"

const RBX::Name& value_IDREF_null = RBX::Name::declare("null", 1);     // 007f37c0
const RBX::Name& value_IDREF_nil = RBX::Name::declare("nil", 2);       // 007f37e0
const RBX::Name& name_referent = RBX::Name::declare("referent", 7);    // 007f3880
const RBX::Name& name_name = RBX::Name::declare("name", 14);           // 007f3940
const RBX::Name& tag_xmlnsxsi = RBX::Name::declare("xmlns:xsi", 5);    // 007f3840
const RBX::Name& tag_roblox = RBX::Name::declare("roblox", 9);         // 007f38a0
const RBX::Name& tag_version = RBX::Name::declare("version", 10);      // 007f38c0
const RBX::Name& tag_External = RBX::Name::declare("External", 11);    // 007f38e0
const RBX::Name& tag_class = RBX::Name::declare("class", 38);          // 007f3b60
const RBX::Name& tag_Item = RBX::Name::declare("Item", 39);            // 007f3b80
const RBX::Name& tag_Properties = RBX::Name::declare("Properties", 40);// 007f3ba0
const RBX::Name& tag_xsinoNamespaceSchemaLocation = RBX::Name::declare("xsi:noNamespaceSchemaLocation", 49); // 007f3c40

bool XmlNameValuePair::isValueEqual(const RBX::Name* value) const
{
	switch (valueType) {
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
	if (valueType == STRING) {
		value = *stringValue;
		return true;
	}

	return false;
}

bool XmlNameValuePair::getValue(const RBX::Name*& value) const
{
	if (valueType == NAME) {
		value = nameValue;
		return true;
	}

	if (valueType == STRING) {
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
	if (valueType == INT) {
		value = intValue;
		return true;
	}

	if (valueType == STRING && RBX::StringConverter<int>::convertToValue(*stringValue, value)) {
		XmlNameValuePair* self = const_cast<XmlNameValuePair*>(this);

		self->clearValue();

		self->intValue = value;
		self->valueType = INT;

		return true;
	}

	return false;
}

bool XmlNameValuePair::getValue(double& value) const
{
	if (valueType == DOUBLE) {
		value = doubleValue;
		return true;
	}

	if (valueType == FLOAT) {
		value = floatValue;
		clearValue();
		doubleValue = value;
		valueType = DOUBLE;
		return true;
	}

	if (valueType == STRING && RBX::StringConverter<double>::convertToValue(*stringValue, value)) {
		clearValue();
		doubleValue = value;
		valueType = DOUBLE;
		return true;
	}

	return false;
}

void XmlNameValuePair::clearValue() const
{
	switch (valueType) {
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
	for (const XmlElement* child = firstChild(); child != NULL; child = child->nextSibling()) {
		if (&child->getTag() == &_tag) {
			return child;
		}
	}

	return NULL;
}

const XmlElement* XmlElement::findNextChildWithSameTag(const XmlElement* node) const
{
	for (const XmlElement* next = node->nextSibling(); next != NULL; next = next->nextSibling()) {
		if (&next->getTag() == &node->getTag()) {
			return next;
		}
	}

	return NULL;
}

const XmlAttribute* XmlElement::findAttribute(const RBX::Name& name) const
{
	for (const XmlAttribute* attribute = attributes.firstChild(); attribute != NULL;
		 attribute = attribute->nextSibling()) {
		if (&attribute->getTag() == &name) {
			return attribute;
		}
	}

	return NULL;
}

XmlAttribute* XmlElement::findAttribute(const RBX::Name& name)
{
	for (XmlAttribute* attribute = attributes.firstChild(); attribute != NULL; attribute = attribute->nextSibling()) {
		if (&attribute->getTag() == &name) {
			return attribute;
		}
	}

	return NULL;
}

template<>
bool XmlNameValuePair::isValueType<RBX::ContentId>() const
{
	return valueType == CONTENTID;
}
