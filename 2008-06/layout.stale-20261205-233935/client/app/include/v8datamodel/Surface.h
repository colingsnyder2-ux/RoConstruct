// =============================================================================
// Surface.h
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/include/v8datamodel/Surface.h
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
#include "v8world/Controller.h"
#include "v8xml/XmlElement.h"
#include "util/SurfaceType.h"
#include "util/NormalId.h"

namespace RBX
{
	class PartInstance;
	class IReferenceBinder;

	class Surface
	{
	private:
		PartInstance* partInstance;
		NormalId surfId;
	public:
		void flat();
		Surface(PartInstance* partInstance, NormalId surfId);
		PartInstance* getPartInstance() const { return partInstance; }  // inline in the target: no function bound anywhere; field at +0, as in getSurfaceType 005f1290
		NormalId getNormalId() const { return surfId; }  // field at +4
		bool isControllable() const;
		SurfaceType getSurfaceType() const;
		void setSurfaceType(SurfaceType type);
		Controller::InputType getInput() const;
		void setSurfaceInput(Controller::InputType value);
		float getParamA() const;
		float getParamB() const;
		void setParamA(float value);
		void setParamB(float value);
		void toggleSurfaceType();
		void writeValue(XmlElement*) const;
		void readValue(const XmlElement*, IReferenceBinder&);
	};
}
