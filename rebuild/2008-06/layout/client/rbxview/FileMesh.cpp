// =============================================================================
// FileMesh.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rbxview/FileMesh.cpp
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

#define NOMINMAX
#include <winsock2.h>
#include "ViewNew/FileMesh.h"
#include <stdio.h>
#include <exception>
#include <string>
#include <vector>

namespace RBX
{
	namespace ViewNew
	{
// removed: dead (OPT:REF), no original identity: FileMesh::loadFromMeshFile
		G3D::ReferenceCountedPointer<RenderBase::Mesh> FileMesh::create(ContentProvider* provider, const G3D::Vector3& scale, MeshId meshFile)
		{
			FileMesh* newMesh = new FileMesh;
			G3D::ReferenceCountedPointer<FileMesh> mesh = newMesh;

			if (!newMesh->loadFromMeshFile(provider, scale, meshFile))
				return NULL;
			else
				return mesh;
		}
	}
}

template class G3D::ReferenceCountedPointer<RBX::ViewNew::FileMesh>;
