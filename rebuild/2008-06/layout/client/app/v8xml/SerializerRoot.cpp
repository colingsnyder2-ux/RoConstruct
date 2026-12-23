// =============================================================================
// SerializerRoot.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8xml/SerializerRoot.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "v8xml/XmlElement.h"
#include "v8xml/SerializerV2.h"
#include "v8xml/XmlSerializer.h"
#include "v8datamodel/DataModel.h"

XmlElement* SerializerV2::newRootElement() {
	static const RBX::Name& tag_xmlnsxmime = RBX::Name::declare("xmlns:xmime", -1);
	XmlElement* root = new XmlElement(tag_roblox);
	root->addAttribute(tag_xmlnsxmime, "http://www.w3.org/2005/05/xmlmime");
	root->addAttribute(tag_xmlnsxsi, "http://www.w3.org/2001/XMLSchema-instance");
	root->addAttribute(tag_xsinoNamespaceSchemaLocation, "http://www.roblox.com/roblox.xsd");
	root->addAttribute(tag_version, 4);
	root->pushBackChild(new XmlElement(tag_External, &value_IDREF_null));
	root->pushBackChild(new XmlElement(tag_External, &value_IDREF_nil));
	return root;
}

void SerializerV2::loadXML(std::istream& stream, RBX::DataModel* dataModel)
{
	TextXmlParser machine(stream.rdbuf());
	std::auto_ptr<XmlElement> root = machine.parse();

	if (root->getTag() == tag_roblox)
	{
		XmlAttribute* version = root->findAttribute(tag_version);
		if (!version->getValue(schemaVersionLoading))
			throw std::runtime_error("SerializerV2::loadXML no version number");

		if (schemaVersionLoading < 4)
			throw std::runtime_error("SerializerV2::loadXML schemaVersionLoading<4");

		load(root.get(), dataModel);
		dataModel->setDirty(false);
	}
	else
	{
		schemaVersionLoading = 1;
		throw std::runtime_error("SerializerV2::loadXML ill-formed XML. No Roblox tag");
	}
}
