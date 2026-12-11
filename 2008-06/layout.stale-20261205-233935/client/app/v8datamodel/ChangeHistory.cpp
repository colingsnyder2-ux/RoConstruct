// =============================================================================
// ChangeHistory.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/ChangeHistory.cpp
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
#include <stdexcept>

namespace {
class RestoreFlag {
    bool& value;
    bool previous;
public:
    explicit RestoreFlag(bool& flag) : value(flag), previous(flag) { value = true; }
    ~RestoreFlag() { value = previous; }
};
}

void RBX::ChangeHistoryService::play()
{
    if (playing) throw std::runtime_error("ChangeHistoryService is currently playing");
    if (!enabled) throw std::runtime_error("ChangeHistoryService is disabled");
    if (forward == history.end()) throw std::runtime_error("Attempt to play beyond change history");
    RestoreFlag restore(playing);
    (*forward)->play();
    backward = forward;
    ++forward;
}

void RBX::ChangeHistoryService::unplay()
{
    if (playing) throw std::runtime_error("ChangeHistoryService is currently playing");
    if (!enabled) throw std::runtime_error("ChangeHistoryService is disabled");
    if (backward == history.begin()) throw std::runtime_error("Attempt to unplay before the change history");
    RestoreFlag restore(playing);
    (*backward)->unplay();
    forward = backward;
    --backward;
}
