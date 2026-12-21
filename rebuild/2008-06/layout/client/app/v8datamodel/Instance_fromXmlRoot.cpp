// =============================================================================
// Instance_fromXmlRoot.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/Instance_fromXmlRoot.cpp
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

// INFERRED: fromXmlRoot is the static Instance::fromXmlRoot of openrbx v8tree/Instance.cpp; the core header does not
#include "v8tree/Instance.h"
#include "v8xml/SerializerV2.h"
#include <boost/scoped_ptr.hpp>

namespace RBX
{
	inline boost::shared_ptr<Instance> fromXmlRoot(XmlElement* root)
	{
		SerializerV2::isolateHandles(root);
		std::vector<boost::shared_ptr<Instance> > instances;
		SerializerV2 serializer;
		serializer.loadInstances(root, instances);
		if (instances.empty())
			return boost::shared_ptr<Instance>();
		return instances.front();
	}

	boost::shared_ptr<Instance> Instance::clone()
	{
		XmlElement* top = SerializerV2::newRootElement();
		top->addChild(write());
		boost::scoped_ptr<XmlElement> root(top);
		return fromXmlRoot(root.get());
	}
}
