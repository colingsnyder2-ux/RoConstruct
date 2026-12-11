// =============================================================================
// X10_SignalAtexit.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/X10_SignalAtexit.cpp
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

#include "reflection/reflection.h"
#include <string>
#include <boost/shared_ptr.hpp>
namespace RBX { class Instance; namespace X10 {
#define STUB(N) struct N { static Reflection::ClassDescriptor& classDescriptor(); };
STUB(StubDHTML) STUB(StubPlayer) STUB(StubClient) STUB(StubInst) STUB(StubPart) STUB(StubHum)
Reflection::SignalDesc<StubDHTML, void(std::string)> ev_DocComplete("DocumentComplete", "url");
Reflection::SignalDesc<StubPlayer, void(std::string, boost::shared_ptr<Instance>)> ev_Chatted("Chatted", "message", "recipient");
Reflection::SignalDesc<StubClient, void(std::string)> ev_ConnRejected("ConnectionRejected", "peer");
Reflection::SignalDesc<StubInst, void(boost::shared_ptr<Instance>)> ev_DescRemoving("DescendantRemoving", "descendant");
Reflection::SignalDesc<StubPart, void(boost::shared_ptr<Instance>)> ev_Touched("Touched", "part");
Reflection::SignalDesc<StubHum, void(bool)> ev_Strafing("Strafing", "strafing");
} }
