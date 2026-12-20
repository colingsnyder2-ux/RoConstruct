// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /I{headers}/variants/writer-2008 /DNATIVE_APPUNIT58C_PENDING
// XmlNameValuePair::toString after the rbxgs donor (v8xml/XmlElement.cpp).
#include "v8xml/XmlElement.h"
#include "v8xml/XmlSerializer.h"
#include "util/Utilities.h"
#include "util/Debug.h"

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
