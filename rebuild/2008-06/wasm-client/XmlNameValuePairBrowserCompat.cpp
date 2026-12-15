// Browser-only XmlNameValuePair value-type predicate.
//
// v8xml/XmlElement.h declares isValueType<T>() without a body. The recovered
// unit that defines the std::string specialization (StopgapLuaPush2008.cpp)
// also carries Lua push stopgaps that do not compile against the browser Lua
// headers, so the specialization is supplied here instead. The body is the
// obvious valueType comparison and matches the recovered ContentId sibling in
// XmlNameValuePairValueType.cpp.
#include "v8xml/XmlElement.h"

template<>
bool XmlNameValuePair::isValueType<std::string>() const
{
	return valueType == STRING;
}
