// =============================================================================
// changehistory__HistoryRecordPlayback.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/changehistory__HistoryRecordPlayback.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "v8datamodel/HistoryRecord.h"
#include "v8tree/Instance.h"
#include <boost/bind.hpp>
#include <algorithm>

void RBX::HistoryRecord::play()
{
    for (iterator it = begin(); it != end(); ++it) it->second.play();
}

void RBX::HistoryRecord::unplay()
{
    for (iterator it = begin(); it != end(); ++it) {
        HistoryItem& item = it->second;
        switch (item.kind) {
        case 1: item.object->setParent(NULL); break;
        case 2:
            std::for_each(item.properties.begin(), item.properties.end(),
                boost::bind(&HistoryItem::unplayProperty, &item, _1));
            break;
        case 3: item.unplay(); break;
        }
    }
}
