// =============================================================================
// Color.h
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/include/util/Color.h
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

#include <G3D/Color3.h>

namespace RBX
{
	class Color
	{
	private:
		G3D::Color3 rgb;

	private:
		Color(float r, float g, float b)
			: rgb(r/255.0f, g/255.0f, b/255.0f)
		{
		}

		const G3D::Color3& color3()
		{
			return rgb;
		}

	public:
		static const G3D::Color3& black();
		static const G3D::Color3& darkGray();
		static const G3D::Color3& red();
		static const G3D::Color3& blue();
		static const G3D::Color3& green();
		static const G3D::Color3& brown();
		static const G3D::Color3& purple();
		static const G3D::Color3& lightGray();
		static const G3D::Color3& lightGreen()
		{
			static Color c(129.0f, 197.0f, 22.0f);
			return c.color3();
		}
		static const G3D::Color3& lightBlue();
		static const G3D::Color3& cyan();
		static const G3D::Color3& orange();
		static const G3D::Color3& yellow();
		static const G3D::Color3& tan()
		{
			static Color c(233.0f, 222.0f, 187.0f);
			return c.color3();
		}
		static const G3D::Color3& pink();
		static const G3D::Color3& white();

		static const G3D::Color3& colorFromIndex8(int index)
		{
			switch (index)
			{
			case 0:
				return red();
			case 1:
				return blue();
			case 2:
				return green();
			case 3:
				return purple();
			case 4:
				return orange();
			case 5:
				return yellow();
			case 6:
				return pink();
			default:
				return tan();
			}
		}
	};
}
