// =============================================================================
// toolsarrow__Inferred_00616320.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/tool/toolsarrow__Inferred_00616320.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: sub_00616320 (placeholder name for 00616320 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include <set>
#include <boost/ref.hpp>
#include "util/Name.h"
#include "v8datamodel/Selection.h"
#include "v8datamodel/PartInstance.h"

namespace RBX
{

boost::reference_wrapper<Selection> sub_00616320(std::set<PartInstance*>::const_iterator first, std::set<PartInstance*>::const_iterator last, boost::reference_wrapper<Selection> selection)
{
	for (; first != last; ++first)
		selection.get().removeFromSelection(*first);
	return selection;
}

}
