// =============================================================================
// ForceField.h
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/include/v8datamodel/ForceField.h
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

#pragma once
#include "v8tree/Instance.h"
#include "util/IRenderable.h"

struct NativeDebrisForceFieldLayout;

namespace RBX
{
	extern char sForceField[];

	class ForceField : public DescribedCreatable<ForceField, Instance, sForceField>,
					   public IRenderable
	{
		friend struct ::NativeDebrisForceFieldLayout; // tests/NativeDebrisForceFieldLayout.cpp offset asserts

	private:
		bool rendered;                                 // +0x140: set after the first render3dAdorn
		int sparkleCycle;                              // +0x144: 0..29, advanced per rendered frame

	public:
		ForceField();                                  // 0062d6b0
		~ForceField()                                  // 0062d820 (deleting 0062d8d0): user-declared, the original
		{                                              // re-stores the ForceField vtables before ~IRenderable
		}

		static bool isProtected(Instance* instance);   // 0062d3d0 (name provisional)

	private:
		static bool hasForceField(Instance* instance);        // 0062d310 (a ForceField child)
		static bool isProtectedRecursive(Instance* instance); // 0062d380 (cdecl: the 0062d3d0 wrapper is a jmp)

	protected:
		virtual bool askSetParent(const Instance* instance) const; // 0062d090

		virtual bool shouldRender3dAdorn() const       // folded 00565950
		{
			return true;
		}

		virtual void render3dAdorn(Adorn* adorn);      // 0062d570
	};
}
