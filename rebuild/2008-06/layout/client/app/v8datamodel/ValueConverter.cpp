// =============================================================================
// ValueConverter.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/ValueConverter.cpp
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

#include <afxwin.h>
#include <atlbase.h>
#include <atlsafe.h>
#include "reflection/type.h"
#include "util/ContentProvider.h"

extern template const char* std::basic_string<char>::c_str() const;
extern SAFEARRAY* __cdecl makeSafeArray(RBX::Reflection::ValueCollection*);

void __cdecl valueToVariant(RBX::Reflection::Value* value, VARIANT* result) {
    if (value->isVoid()) { result->vt = VT_NULL; return; }
    if (value->isType<int>()) { ATL::CComVariant v(value->cast<int>()); v.Detach(result); return; }
    if (value->isType<bool>()) { ATL::CComVariant v(value->cast<bool>()); v.Detach(result); return; }
    if (value->isType<float>()) { ATL::CComVariant v(value->cast<float>()); v.Detach(result); return; }
    if (value->isType<double>()) { ATL::CComVariant v(value->cast<double>()); v.Detach(result); return; }
    if (value->isType<std::string>()) { ATL::CComVariant v(value->cast<std::string>().c_str()); v.Detach(result); return; }
    if (value->isType<RBX::ContentId>()) { ATL::CComVariant v(value->cast<RBX::ContentId>().c_str()); v.Detach(result); return; }
    if (value->isType<RBX::Reflection::ValueCollection>()) {
        ATL::CComVariant v(makeSafeArray(const_cast<RBX::Reflection::ValueCollection*>(&value->asRef<RBX::Reflection::ValueCollection>())));
        v.Detach(result);
        return;
    }
    result->vt = VT_EMPTY;
}
