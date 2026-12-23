// =============================================================================
// TypedPropertyDescriptorValueOrderMember.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/TypedPropertyDescriptorValueOrderMember.cpp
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

#include "v8datamodel/PartInstance.h"
#include <G3D/CoordinateFrame.h>

namespace RBX { namespace Reflection {
		// INFERRED: reproduce original getValue argument order for bool.
		template <>
		bool TypedPropertyDescriptor<bool>::equalValues(const DescribedBase* a, const DescribedBase* b) const
		{
			return getValue(a) == getValue(b);
		}
		template class TypedPropertyDescriptor<bool>;

		// INFERRED: reproduce original getValue argument order for float.
		template <>
		bool TypedPropertyDescriptor<float>::equalValues(const DescribedBase* a, const DescribedBase* b) const
		{
			return getValue(a) == getValue(b);
		}
		template class TypedPropertyDescriptor<float>;

		// INFERRED: reproduce original getValue argument order for BrickColor.
		template <>
		bool TypedPropertyDescriptor<BrickColor>::equalValues(const DescribedBase* a, const DescribedBase* b) const
		{
			return getValue(a) == getValue(b);
		}
		template <>
		bool TypedPropertyDescriptor<BrickColor>::hasStringValue() const
		{
			return false;
		}
		template class TypedPropertyDescriptor<BrickColor>;

		// INFERRED: reproduce original getValue argument order for G3D::CoordinateFrame.
		template <>
		bool TypedPropertyDescriptor<G3D::CoordinateFrame>::equalValues(const DescribedBase* a, const DescribedBase* b) const
		{
			return getValue(a) == getValue(b);
		}
		template <>
		bool TypedPropertyDescriptor<G3D::CoordinateFrame>::hasStringValue() const
		{
			return false;
		}
		template class TypedPropertyDescriptor<G3D::CoordinateFrame>;
}}
