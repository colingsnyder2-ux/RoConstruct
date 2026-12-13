// =============================================================================
// XmlElement__XmlNameValuePair.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8xml/XmlNameValuePair.cpp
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

// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD
#include "v8xml/XmlElement.h"

// dedup: XmlNameValuePair::isValueEqual defined in client_app_v8xml_XmlElement.cpp.obj














// dedup: XmlNameValuePair::getValue defined in client_app_v8xml_XmlElement.cpp.obj









// dedup: XmlNameValuePair::getValue defined in client_app_v8xml_XmlElement.cpp.obj






















// 0057c3d0 ?getValue@XmlNameValuePair@@QBE_NAAVContentId@RBX@@@Z
// STRING path: temporary ContentId(const std::string&) 00615440, assign, clearValue 0057c2d0, new ContentId copy (0x20).
bool XmlNameValuePair::getValue(RBX::ContentId& value) const
{
	if (valueType == CONTENTID) {
		value = *contentIdValue;
		return true;
	}

	if (valueType == STRING) {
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
	if (valueType == UINT) {
		value = uintValue;
		return true;
	}

	if (valueType == STRING) {
		if (RBX::StringConverter<unsigned>::convertToValue(*stringValue, value)) {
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
	if (valueType == BOOL) {
		value = boolValue;
		return true;
	}

	if (valueType == STRING) {
		if (RBX::StringConverter<bool>::convertToValue(*stringValue, value)) {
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
	if (valueType == FLOAT) {
		value = floatValue;
		return true;
	}

	if (valueType == STRING) {
		if (RBX::StringConverter<float>::convertToValue(*stringValue, value)) {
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
	if (valueType == NAME && *nameValue == value_IDREF_null) {
		clearValue();
		handleValue = new RBX::InstanceHandle(NULL);
		valueType = HANDLE;
	}
	else if (valueType == STRING && value_IDREF_null == *stringValue) {
		clearValue();
		handleValue = new RBX::InstanceHandle(NULL);
		valueType = HANDLE;
	}
	else if (valueType == STRING && *stringValue == "") {
		clearValue();
		handleValue = new RBX::InstanceHandle(NULL);
		valueType = HANDLE;
	}

	if (valueType == HANDLE) {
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
	if (valueType == HANDLE) {
		std::map<RBX::Instance*, RBX::InstanceHandle>::const_iterator iter = handles.find(handleValue->getTarget().get());
		if (iter != handles.end())
			*handleValue = iter->second;
	}
}
