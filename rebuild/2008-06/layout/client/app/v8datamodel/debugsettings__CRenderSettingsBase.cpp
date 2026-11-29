// =============================================================================
// debugsettings__CRenderSettingsBase.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/debugsettings__CRenderSettingsBase.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "CRenderSettings.h"
#include <G3D/format.h>
#include <stdexcept>

char sRenderSettings[] = "RenderSettings";

namespace RBX
{
template<typename Class, const char* ClassName>
GlobalSettingsItem<Class, ClassName>::GlobalSettingsItem()
{
    this->setName(ClassName);
    if (sing) throw std::runtime_error(G3D::format("singleton %s already exists", ClassName));
    sing = this;
}

template<typename Class, const char* ClassName>
GlobalSettingsItem<Class, ClassName>::~GlobalSettingsItem()
{
    sing = NULL;
}

template<> const Name& FactoryProduct<CRenderSettings, GlobalSettings::Item, sRenderSettings>::getClassName() const
{
    return Name::declare<sRenderSettings>();
}

template GlobalSettingsItem<CRenderSettings, sRenderSettings>::GlobalSettingsItem();
template GlobalSettingsItem<CRenderSettings, sRenderSettings>::~GlobalSettingsItem();
}
