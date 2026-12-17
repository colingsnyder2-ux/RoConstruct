// =============================================================================
// PXEnumTemplates2008.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/win/PXEnumTemplates2008.cpp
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

#include "Common/XTPPropExchange.h"
#include "Calendar/XTPCalendarDefines.h"
#include "TaskPanel/XTPTaskPanelDefines.h"
#include "reflection/Metadata.h"
#include "reflection/reflection.h"

namespace RBX { namespace Reflection { namespace Metadata {

			RBX::Reflection::Metadata::Member* Reflection::lookup(const RBX::Reflection::PropertyDescriptor& descriptor) const
			{
				if (RBX::Reflection::Metadata::Class* item = lookup(descriptor.owner, false))
					if (RBX::Reflection::Metadata::Properties* members = item->findFirstChildOfType<RBX::Reflection::Metadata::Properties>())
					return static_cast<RBX::Reflection::Metadata::Member*>(members->findFirstChildByName(descriptor.name.toString()));
				return NULL;
			}

			RBX::Reflection::Metadata::Member* Reflection::lookup(const RBX::Reflection::FunctionDescriptor& descriptor) const
			{
				if (RBX::Reflection::Metadata::Class* item = lookup(descriptor.owner, false))
					if (RBX::Reflection::Metadata::Functions* members = item->findFirstChildOfType<RBX::Reflection::Metadata::Functions>())
					return static_cast<RBX::Reflection::Metadata::Member*>(members->findFirstChildByName(descriptor.name.toString()));
				return NULL;
			}

			RBX::Reflection::Metadata::Member* Reflection::lookup(const RBX::Reflection::SignalDescriptor& descriptor) const
			{
				if (RBX::Reflection::Metadata::Class* item = lookup(descriptor.owner, false))
					if (RBX::Reflection::Metadata::Events* members = item->findFirstChildOfType<RBX::Reflection::Metadata::Events>())
					return static_cast<RBX::Reflection::Metadata::Member*>(members->findFirstChildByName(descriptor.name.toString()));
				return NULL;
			}

}}} // namespace RBX::Reflection::Metadata

// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
template BOOL AFX_CDECL PX_Enum<XTPCalendarPatternEnd>(CXTPPropExchange*, LPCTSTR, XTPCalendarPatternEnd&,
    XTPCalendarPatternEnd);
template BOOL AFX_CDECL PX_Enum<XTPTaskPanelItemLayout>(CXTPPropExchange*, LPCTSTR, XTPTaskPanelItemLayout&,
    XTPTaskPanelItemLayout);
template BOOL AFX_CDECL PX_Enum<XTPTaskPanelItemType>(CXTPPropExchange*, LPCTSTR, XTPTaskPanelItemType&,
    XTPTaskPanelItemType);
template RBX::Reflection::Metadata::Classes* RBX::Instance::findFirstChildOfType<RBX::Reflection::Metadata::Classes>() const;
template RBX::Reflection::Metadata::Properties* RBX::Instance::findFirstChildOfType<RBX::Reflection::Metadata::Properties>() const;
template RBX::Reflection::Metadata::Functions* RBX::Instance::findFirstChildOfType<RBX::Reflection::Metadata::Functions>() const;
template RBX::Reflection::Metadata::Events* RBX::Instance::findFirstChildOfType<RBX::Reflection::Metadata::Events>() const;
