// =============================================================================
// BrickMesh.h
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rbxview/BrickMesh.h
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
// 2008-06 native RBX::ViewNew::BrickMesh (inactive; only what the ViewNew units here use).
//   vtable 00826e7c .?AVBrickMesh@ViewNew@RBX@@ -> RenderBase::Mesh -> ReferenceCountedObject (mdisp 0; no MeshFactory
//   base); one slot (??_G 004e54c0). ctor 004e53c0 (meshKind 1; ret 0x1c) and the cache in 004e54e0 / 004e5300 are not
//   recovered here (their helpers 004e2c80 / 004e3720 / 004e3570 and globals 0096de64 / 00942ec4 / 00972758 are
//   unnamed).
//   normalPerturbation  const float 0.05f at 00826e3c, read by the BrickMesh unit (004de50e..) and by the PBB
//                       perturbation ctor 004f2030 (fld [00826e3c]).
//   Static cache (pass 2; definitions and bodies in native-headers/ViewNewBrickBuild2008/BrickMeshCache2008.h):
//   cache 00972754 (new 0x30 in initCache 004e5360), once flag 00972870 (call_once 00557330), flushCache 004e5670
//   (called by the ViewG3D / ViewRbxGfx dtors 004dc2c0 / 004db58c), releaseUnused 004e5710. Cache, cache, cacheFlag,
//   initCache and releaseUnused are descriptive names (no symbols); flushCache follows the donor BrickMesh.h.
#include "ViewNew/RenderBaseMesh.h"
#include <G3D/Vector4.h>
#include <boost/thread/once.hpp>

namespace RBX
{
	class BrickColor;
	namespace ViewNew
	{
		class RenderSurfaceTypes;  // full definition: ViewNew/QuadVolume.h; by-value params only need the declaration
		class BrickMesh : public RenderBase::Mesh
		{
		public:
			static const float normalPerturbation;    // 00826e3c
			static const float bevel;                 // 00826e38 (0.0f; read only by the PBB Face / Side strips)

			struct Cache;
		private:
			static Cache* cache;                      // 00972754
			static boost::once_flag cacheFlag;        // 00972870
			static void initCache();                  // 004e5360
			static void releaseUnused();              // 004e5710
		public:
			static void flushCache();                 // 004e5670
			// 004dcaa0 (thiscall ret 0x18, `this` unused; only caller the seven-argument bevel builder 004e3720, four
			// calls). INFERRED: the name. Body: native-classes/ViewNewBrickMeshBuild2008.cpp. Spelled without the
			// LevelRef typedef, which the partsurface-profile copy of RenderBaseMesh.h does not declare.
			void appendBevelQuad(G3D::ReferenceCountedPointer<RenderBase::Mesh::Level>& level, int a, int b, int c, int d,
				int* corners);
			// 004e2c80 (thiscall ret 0xc): plain brick level: a Level (new 0x28, QUADS) appended to levels, six
			// buildBevelFace instances (004de360..004e2040, Fn_004de360.cpp) and, when meshBevel (0x972758) is
			// positive, the twelve flat bevel quads and eight corner triangles. INFERRED: the name.
			void buildPlain(const G3D::Vector3& size, RenderSurfaceTypes surfaceTypes, BrickColor color);
			// 004e3720 (thiscall ret 0x1c): the bevelled builder; four extra arguments (unsigned* / Vector4* / unsigned* / float)
			// are INFERRED from the callers' pushes. INFERRED: the name.
			void buildBevel(const G3D::Vector3& size, RenderSurfaceTypes surfaceTypes, BrickColor color, const unsigned* atlasIndices, const G3D::Vector4* rectangles, const unsigned* flags, float margin);
		};
	}
}
