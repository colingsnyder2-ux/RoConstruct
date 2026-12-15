// 2008 XmlElement.cpp serialization behavior and tag IDs 45/46/48 from the
// client source in tools/rbxgs/Client/App/v8xml/XmlElement.cpp.
#include "v8xml/XmlElement.h"
#include "v8xml/XmlSerializer.h"
#include "util/Utilities.h"
#include <cstdio>

const RBX::Name& name_xsinil = RBX::Name::declare("xsi:nil", 3);
const RBX::Name& tag_hash = RBX::Name::declare("hash", 45);
const RBX::Name& tag_null = RBX::Name::declare("null", -1);
const RBX::Name& tag_mimeType = RBX::Name::declare("mimeType", 48);

std::string XmlNameValuePair::toString(XmlWriter* writer) const
{
	switch (valueType)
	{
	case NONE: return "";
	case BOOL: return RBX::StringConverter<bool>::convertToString(boolValue);
	case INT: return RBX::StringConverter<int>::convertToString(intValue);
	case UINT: return RBX::StringConverter<unsigned>::convertToString(uintValue);
	case FLOAT: return RBX::StringConverter<float>::convertToString(floatValue);
	case NAME: return nameValue->toString();
	case HANDLE:
		if (!handleValue->getTarget()) return value_IDREF_null.name;
		{
			char buffer[32];
			std::sprintf(buffer, "RBX%d", writer->getHandleIndex(*handleValue));
			return buffer;
		}
	case STRING: return *stringValue;
	case CONTENTID: return contentIdValue->toString();
	default: return "";
	}
}

