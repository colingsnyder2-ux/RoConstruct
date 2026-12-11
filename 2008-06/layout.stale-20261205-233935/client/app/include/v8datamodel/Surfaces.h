// =============================================================================
// Surfaces.h
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/include/v8datamodel/Surfaces.h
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

#pragma once
#include <boost/noncopyable.hpp>
#include "v8datamodel/Surface.h"
#include "util/Vector6.h"

namespace RBX
{
	namespace Reflection { class PropertyDescriptor; }
	class PartInstance;

	class Surfaces : public boost::noncopyable
	{
	private:
		Surface Top, Bottom, Left, Right, Front, Back;
	public:
		Surfaces(PartInstance*);
		const Surface& operator[](NormalId) const;
		Surface& operator[](NormalId);
		Vector6<SurfaceType> surf6() const;
		const Reflection::PropertyDescriptor& getSurfaceType(NormalId) const;
		const Reflection::PropertyDescriptor& getSurfaceInput(NormalId) const;
		const Reflection::PropertyDescriptor& getParamA(NormalId) const;
		const Reflection::PropertyDescriptor& getParamB(NormalId) const;
		const bool isStandardPart() const;
		static bool isSurfaceDescriptor(const Reflection::PropertyDescriptor&);
	public:
		void readProperties(const XmlElement* element, IReferenceBinder& binder);   // INFERRED (header-add): evidence: 005eece0 call 0x5f17a0 with ecx = result of PartInstance::getSurfaces (Surfaces&), args (const XmlElement*, IReferenceBinder&) - byte-proved by 005eecc0
	};
}
