// =============================================================================
// MegaDragger.h
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/include/tool/MegaDragger.h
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
#include <boost/weak_ptr.hpp>
#include <vector>
#include <G3D/Vector3.h>
#include <G3D/Matrix3.h>
#include "util/UIEvent.h"

namespace RBX
{
	class ContactManager;
	class PVInstance;
	class PartInstance;
	class RootInstance;

	class MegaDragger
	{
	private:
		boost::weak_ptr<PartInstance> mousePart;
		std::vector<boost::weak_ptr<PartInstance> > dragParts;
		bool joined;
		RootInstance* rootInstance;
		ContactManager& contactManager;
	public:
		MegaDragger(PartInstance*, const std::vector<boost::weak_ptr<PartInstance> >&, RootInstance*);
		MegaDragger(PartInstance*, const std::vector<PVInstance*>&, RootInstance*);
		~MegaDragger();
		void startDragging();
		void continueDragging();
		void finishDragging();
		bool mousePartAlive();
		boost::weak_ptr<PartInstance> getMousePart()                     // 00665aa0 (inline, emitted out of line in the PartDragTool unit)
		{
			return mousePart;
		}
		bool anyDragPartAlive();
		void alignAndCleanParts();
		G3D::Vector3 hitObjectOrPlane(const UIEvent&);
		G3D::Vector3 safeMoveYDrop(const G3D::Vector3&);
		G3D::Vector3 safeMoveAlongLine(const G3D::Vector3&);
		G3D::Vector3 safeMoveNoDrop(const G3D::Vector3&);
		void safeRotate(const G3D::Matrix3&);
	};
}
