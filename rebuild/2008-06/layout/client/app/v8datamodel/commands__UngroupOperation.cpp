// =============================================================================
// commands__UngroupOperation.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/commands__UngroupOperation.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "v8tree/Instance.h"
#include <vector>

namespace RBX
{

struct UngroupOperation {
	std::vector<Instance*>* children;
	bool* changed;
	UngroupOperation(std::vector<Instance*>& c, bool& b) : children(&c), changed(&b) {}
	void operator()(const boost::shared_ptr<Instance>&) const;
};

void UngroupOperation::operator()(const boost::shared_ptr<Instance>& item) const {
	if (item->numChildren() > 0) {
		for (unsigned int i = 0; i < item->numChildren(); ++i) {
			Instance* child = item->getChild(i);
			children->push_back(child);
		}
		item->removeAllChildren();
		item->setParent(NULL);
		*changed = true;
	}
}

}
