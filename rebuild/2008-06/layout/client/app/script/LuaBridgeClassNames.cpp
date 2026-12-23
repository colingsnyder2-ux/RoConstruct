// =============================================================================
// LuaBridgeClassNames.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/script/LuaBridgeClassNames.cpp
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

#include "LuaBridge2008/LuaBridge2008.h"
#include "script/ThreadRef.h"
#include "reflection/signal.h"
#include <boost/signals/connection.hpp>

namespace RBX { namespace Lua {
template<> const char* Bridge<boost::shared_ptr<ThreadRef::Node>, true>::className = "shared_ptr<ThreadRef::Node>";
template<> const char* Bridge<boost::shared_ptr<Reflection::DescribedBase>, false>::className = "Object";
template<> const char* Bridge<boost::shared_ptr<Reflection::SignalInstance>, false>::className = "RBXScriptSignal";
template<> const char* Bridge<boost::signals::connection, true>::className = "RBXScriptConnection";
}}
