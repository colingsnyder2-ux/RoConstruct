// =============================================================================
// CScriptEditor_marshal.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/win/CScriptEditor_marshal.cpp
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

#include "CScriptEditor.h"
#include "script/Script.h"
#include "v8datamodel/DataModel.h"

namespace RBX
{
	// INFERRED: original copies PropertyChanged inline (see Fn_004649f0.cpp); RBXASSERT in ConstProperty(desc, inst) is empty in release flags.
	inline Reflection::Property::Property(const Property& other) : ConstProperty(other) {}
	inline PropertyChanged::PropertyChanged(const PropertyChanged& other)
		: property(Reflection::Property(other.property.getDescriptor(), other.property.getInstance())) {}
}

void CScriptEditor::marshal(const RBX::Instance* source, RBX::PropertyChanged event) throw()
{
	if (&event.getDescriptor() == &RBX::Script::prop_EmbeddedSourceCode)
		RBX::MarshaledListener<RBX::Instance, RBX::PropertyChanged>::marshal(source, event);
	else if (&event.getDescriptor() == &RBX::Instance::desc_Name)
		RBX::MarshaledListener<RBX::Instance, RBX::PropertyChanged>::marshal(source, event);
}
