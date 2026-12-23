// =============================================================================
// Z3_SharedPtrDeleterInst.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/Z3_SharedPtrDeleterInst.cpp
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

#include "LuaHtmlBinder2008/LuaHtmlBinder2008.h"
#include "v8datamodel/DataModel.h"
#include "script/ScriptContext.h"
#include "v8datamodel/Stats.h"
#include "v8datamodel/Selection.h"
typedef RBX::Creatable<RBX::Instance>::Deleter D_;
template<class T> boost::shared_ptr<T> mk_(T* s) { return boost::shared_ptr<T>(s, D_()); }
#define MK(T, N) boost::shared_ptr<T> mkA##N(T* s) { return mk_<T>(s); } boost::shared_ptr<T> mkB##N(T* s) { return mk_<T>(s); } boost::shared_ptr<T> mkC##N(T* s) { return mk_<T>(s); }
MK(RBX::ScriptContext, 1)
MK(RBX::Stats::TypedStatsItem<bool>, 2)
MK(RBX::FilteredSelection<RBX::Instance>, 3)
