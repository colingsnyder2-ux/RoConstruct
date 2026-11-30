// =============================================================================
// TwinInst_00448220.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/TwinInst_00448220.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "reflection/Metadata.h"
#include "reflection/reflection.h"
#include "CRenderSettings.h"
template class RBX::Reflection::EnumPropDescriptor<class CRenderSettings,enum CRenderSettings::GraphicsMode>;
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,enum CRenderSettings::GraphicsMode>::EnumPropDescriptor(
    char const*,
    char const*,
    CRenderSettings::GraphicsMode (CRenderSettings::*)() const,
    void (CRenderSettings::*)(CRenderSettings::GraphicsMode),
    RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,enum CRenderSettings::GraphicsMode>::EnumPropDescriptor(
    char const*,
    char const*,
    CRenderSettings::GraphicsMode (CRenderSettings::*)() const,
    void (CRenderSettings::*)(CRenderSettings::GraphicsMode const&),
    RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,enum CRenderSettings::GraphicsMode>::EnumPropDescriptor(
    char const*,
    char const*,
    CRenderSettings::GraphicsMode (CRenderSettings::*)(),
    void (CRenderSettings::*)(CRenderSettings::GraphicsMode),
    RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,enum CRenderSettings::GraphicsMode>::EnumPropDescriptor(
    char const*,
    char const*,
    CRenderSettings::GraphicsMode (CRenderSettings::*)(),
    void (CRenderSettings::*)(CRenderSettings::GraphicsMode const&),
    RBX::Reflection::PropertyDescriptor::Functionality);
