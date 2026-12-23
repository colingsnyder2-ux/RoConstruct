// =============================================================================
// RenderBase_isFinite_isReasonable.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8kernel/RenderBase_isFinite_isReasonable.cpp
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

#include "RenderLib/SceneManager2008.h"
#include <G3D/g3dmath.h>
#include <algorithm>
namespace RBX { namespace RenderBase {
		static bool isFinite(const G3D::Matrix3& m)
		{
			for (int i = 0; i < 3; ++i) {
				for (int j = 0; j < 3; ++j) {
					if (!G3D::isFinite(m[i][j])) {
						return false;
					}
				}
			}

			return true;
		}

		static bool isReasonable(const G3D::Vector3& v)
		{
			if (!v.isFinite()) {
				return false;
			}

			for (int i = 0; i < 3; ++i) {
				if (G3D::abs(v[i]) > 1e10) {
					return false;
				}
			}

			return true;
		}

		static bool isReasonable(const G3D::CoordinateFrame& cframe)
		{
			return isReasonable(cframe.translation) && isFinite(cframe.rotation);
		}

		void AggregatingSceneManager::Bucket::addToQueue(const G3D::ReferenceCountedPointer<Chunk>& chunk)
		{
			if (chunk->aggregate.createStrongPtr().notNull()) {
				return;
			}

			if (chunk->getMesh().isNull()) {
				return;
			}

			if (chunk->getMesh()->detailLevel(1.0f)->primitive != G3D::RenderDevice::QUADS) {
				return;
			}

			if (!isReasonable(chunk->cframe())) {
				return;
			}

			if (std::find(queue.begin(), queue.end(), chunk) != queue.end()) {
				return;
			}

			queue.push_back(chunk);
		}

	} }
