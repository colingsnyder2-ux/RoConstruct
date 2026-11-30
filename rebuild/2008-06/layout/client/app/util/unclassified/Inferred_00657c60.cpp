// =============================================================================
// Inferred_00657c60.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/util/unclassified/Inferred_00657c60.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "boost/algorithm/string/detail/classification.hpp"
#include "util/Name.h"

namespace boost
{
namespace algorithm
{
namespace detail
{

template<typename ForwardIteratorT, typename PredicateT>
ForwardIteratorT trim_begin(ForwardIteratorT InBegin, ForwardIteratorT InEnd, PredicateT IsSpace)
{
	ForwardIteratorT It = InBegin;
	for (; It != InEnd; ++It)
	{
		if (!IsSpace(*It))
			return It;
	}
	return It;
}

template std::string::iterator trim_begin<std::string::iterator, is_classifiedF>(
	std::string::iterator,
	std::string::iterator,
	is_classifiedF);

}
}
}
