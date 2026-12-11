// =============================================================================
// TypedPropertyDescriptorValueOrderForced2008.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/TypedPropertyDescriptorValueOrderForced2008.cpp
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

#include "v8datamodel/PartInstance.h"
#include <G3D/CoordinateFrame.h>

namespace RBX { namespace Reflection {
	// STOPGAP: reproduce target argument order for bool.
	template <>
	__declspec(noinline) bool TypedPropertyDescriptor<bool>::equalValues(const DescribedBase* a, const DescribedBase* b) const
	{
		return getValue(a) == getValue(b);
	}
	static __declspec(noinline) bool keep_Bool(TypedPropertyDescriptor<bool>* self, const DescribedBase* a, const DescribedBase* b)
	{
		return self->TypedPropertyDescriptor<bool>::equalValues(a, b);
	}

	// STOPGAP: reproduce target argument order for float.
	template <>
	__declspec(noinline) bool TypedPropertyDescriptor<float>::equalValues(const DescribedBase* a, const DescribedBase* b) const
	{
		return getValue(a) == getValue(b);
	}
	static __declspec(noinline) bool keep_Float(TypedPropertyDescriptor<float>* self, const DescribedBase* a, const DescribedBase* b)
	{
		return self->TypedPropertyDescriptor<float>::equalValues(a, b);
	}

	// STOPGAP: reproduce target argument order for BrickColor.
	template <>
	__declspec(noinline) bool TypedPropertyDescriptor<BrickColor>::equalValues(const DescribedBase* a, const DescribedBase* b) const
	{
		return getValue(a) == getValue(b);
	}
	static __declspec(noinline) bool keep_BrickColor(TypedPropertyDescriptor<BrickColor>* self, const DescribedBase* a, const DescribedBase* b)
	{
		return self->TypedPropertyDescriptor<BrickColor>::equalValues(a, b);
	}

	// STOPGAP: reproduce target argument order for G3D::CoordinateFrame.
	template <>
	__declspec(noinline) bool TypedPropertyDescriptor<G3D::CoordinateFrame>::equalValues(const DescribedBase* a, const DescribedBase* b) const
	{
		return getValue(a) == getValue(b);
	}
	static __declspec(noinline) bool keep_CoordinateFrame(TypedPropertyDescriptor<G3D::CoordinateFrame>* self, const DescribedBase* a, const DescribedBase* b)
	{
		return self->TypedPropertyDescriptor<G3D::CoordinateFrame>::equalValues(a, b);
	}
}}
