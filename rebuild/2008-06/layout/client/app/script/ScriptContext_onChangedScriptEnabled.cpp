// =============================================================================
// ScriptContext_onChangedScriptEnabled.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/script/ScriptContext_onChangedScriptEnabled.cpp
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

#include "script/ScriptContext.h"
#include "script/Script.h"
#include <string>

void RBX::ScriptContext::onChangedScriptEnabled(const Reflection::PropertyDescriptor&)
{
	if (scriptsDisabled)
		startPendingScripts();
}

// INFERRED: caller (CRobloxTreeCtrl::OnLButtonDblClk) declares the result as shared_ptr<Instance>; Script* converts implicitly.
boost::shared_ptr<RBX::Instance> sub_004236d0(const boost::shared_ptr<RBX::Instance>& source)
{
	return boost::dynamic_pointer_cast<RBX::Script>(source);
}

struct Name {
	int pad;
	std::string value;
	const char* text() const;
};
const char* Name::text() const { return value.c_str(); }
