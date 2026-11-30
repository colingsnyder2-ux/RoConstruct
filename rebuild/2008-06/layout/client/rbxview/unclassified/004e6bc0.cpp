// =============================================================================
// 004e6bc0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/rbxview/unclassified/004e6bc0.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "ViewNew/PartChunk.h"
#include "v8datamodel/Decal.h"

namespace RBX
{
	namespace ViewNew
	{
		void Texture::onTexturePropertyChanged(const Reflection::PropertyDescriptor* descriptor)
		{
			__assume(descriptor != 0);
			if (descriptor == &FaceInstance::prop_Face)
				invalidateMesh();
			else if (descriptor == &RBX::Decal::prop_Texture || descriptor == &RBX::Decal::prop_Specular || descriptor == &RBX::Decal::prop_Shiny)
				invalidateMaterial();
			else if (descriptor == &RBX::Texture::prop_StudsPerTileU || descriptor == &RBX::Texture::prop_StudsPerTileV)
				invalidateMesh();
		}
	}
}
