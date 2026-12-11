// =============================================================================
// PropGrid__WF_ContentItem_Vector3Item_0043e840.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/win/PropGrid__WF_ContentItem_Vector3Item_0043e840.cpp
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

#include <afxwin.h>
#include <afxdlgs.h>
#include <string>
#include "PropertyGridItems2008.h"

// NEEDS-DECL: template<class T> struct RBX::StringConverter { static bool convertToValue(const std::string&, T&); };

template ContentItem<RBX::Soundscape::SoundId>::ContentItem(
    const RBX::Reflection::TypedPropertyDescriptor<RBX::Soundscape::SoundId>* property,
    CPropGrid* grid);
template ContentItem<RBX::TextureId>::ContentItem(
    const RBX::Reflection::TypedPropertyDescriptor<RBX::TextureId>* property,
    CPropGrid* grid);

BOOL Vector3Item::OnAfterEdit(CString& strValue)
{
    G3D::Vector3 v(0.0f, 0.0f, 0.0f);
    std::string text((LPCSTR)strValue);
    return RBX::StringConverter<G3D::Vector3>::convertToValue(text, v);
}

void Vector3Item::update(RBX::SelectionGroup* group)
{
    Vector3ItemBase::update(group);
    for (int i = 0; i < 3; ++i) {
        if (components[i] != 0)
            components[i]->update(group);
    }
}
