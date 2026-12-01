// =============================================================================
// ChangeHistoryReset.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/ChangeHistoryReset.cpp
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

#include "v8datamodel/ChangeHistoryService.h"
#include "v8datamodel/HistoryRecord.h"
#include <boost/checked_delete.hpp>
#include <algorithm>

typedef std::list<RBX::HistoryRecord*>::iterator HistoryIterator;
namespace std
{
template<> __forceinline boost::checked_deleter<RBX::HistoryRecord> for_each(
    HistoryIterator first, HistoryIterator last, boost::checked_deleter<RBX::HistoryRecord> deleter)
{
    _Checked_iterator_base_helper<HistoryIterator>::_Checked_iterator_base_type begin(_CHECKED_BASE(first));
    _Checked_iterator_base_helper<HistoryIterator>::_Checked_iterator_base_type end(_CHECKED_BASE(last));
    for (; begin != end; ++begin) deleter(*begin);
    return deleter;
}
}

void RBX::ChangeHistoryService::reset()
{
    if (current) {
        delete current;
        current = new HistoryRecord(this);
    }
    std::for_each(history.begin(), history.end(), boost::checked_deleter<HistoryRecord>());
    history.clear();
    forward = history.end();
    backward = history.begin();
}
