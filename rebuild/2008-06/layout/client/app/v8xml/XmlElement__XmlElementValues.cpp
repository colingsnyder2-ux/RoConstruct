// =============================================================================
// XmlElement__XmlElementValues.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/v8xml/XmlElement__XmlElementValues.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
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
