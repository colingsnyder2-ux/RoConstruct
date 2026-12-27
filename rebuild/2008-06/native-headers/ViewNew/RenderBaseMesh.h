#pragma once
// 2008-06 native RBX::RenderBase::Mesh / Mesh::Level (inactive; base declarations for the ViewNew meshes).
// The RenderBase library bodies themselves (00547f60..0054c...) are compiled /Od and are not recovered here.
//   Mesh     vtable 0082d028 .?AVMesh@RenderBase@RBX@@ -> G3D::ReferenceCountedObject (mdisp 0); one slot (??_G 0054a9c0).
//            ctor 00548570 (out of line): ReferenceCountedObject 00472990, levels +0xc (Array ctor 0054bec0),
//            shadowSurface +0x18 (0054a9f0), two std::vector members +0x50 (_Buy 0054c500: 2-byte elements) and
//            +0x68 (_Buy 0054d940: 0xc-byte elements), once-only initStatics 00547f60 (flag 00973980),
//            debugBoundingRadius +0x4c = 0, subMesh +0x80 = NULL, +0x84 = 0.
//            dtor 00548a90 (out of line; every ViewNew mesh ??_G 004e54c0 calls it directly).
//   size     0x88: the derived meshes add no fields (BrickMesh 004e53c0 / SphereMesh 004fcfb0 only store +0x84).
//   +0x84    a per-class mesh kind set after Mesh() by each derived constructor (BrickMesh 1, SphereMesh 2, ...).
//   +0x80    an owned Ogre sub-mesh: the dtor deletes it through its non-virtual deleting destructor 0054ac70
//            (-> 006824e0, an exe-local Ogre::SubMesh subclass) and unregisters it.
//   Level    vtable 00826e4c .?AVLevel@Mesh@RenderBase@RBX@@ -> ReferenceCountedObject; header-inline ctor 004dd2e0
//            (indexArray +0xc zeroed, primitive +0x18, dirty +0x1c = true, +0x20 = -1, subMesh +0x24 = NULL);
//            size 0x28 (SphereMesh 004fcfb0 news 0x28); dtor 005489b0 out of line (??_G 004dd340).
//            Level cleanup 005486e0 sets +0x1c and deletes +0x24 like Mesh +0x80.
//   ShadowSurface +0x18 (0x34): four G3D::Array (ctors 0054bf50, 00481520, 0054bfe0, 00481520) and a
//            ReferenceCountedPointer<Level> +0x30 (0x4f0810). Array element types follow the donor RenderLib Mesh.h
//            (the Array layout does not depend on them).
#include <G3D/ReferenceCount.h>
#include <G3D/Array.h>
#include <G3D/Vector2.h>
#include <G3D/Vector3.h>
#include <G3D/MeshAlg.h>
#include <GLG3D/RenderDevice.h>
#include <vector>

struct NativeViewNewLayout;
namespace G3D { class VAR; }

namespace Ogre
{
	class AxisAlignedBox;
	class GeometryBuilder;
	class VisualEngine; // OgreRbx/VisualEngine2008.h (makeSWSubMesh 00549a50 receiver)
	class MeshPtr;
	class RbxSubMesh; // incomplete: only owned through a pointer (deleted via 0054ac70)
}

namespace RBX
{
	namespace RenderNew
	{
		class RenderScene;
	}
	namespace ViewNew
	{
		class BrickMesh;
	}
	namespace RenderBase
	{
		class Chunk;
		class Mesh : public G3D::ReferenceCountedObject
		{
			friend struct ::NativeViewNewLayout;
			// INFERRED (the 2007 analog, openrbx RenderLibNew Mesh.h, declares friend class RenderScene): RenderNew::
			// RenderScene::render 007ab0a0 reads levels (+0xc size), subMesh +0x80 (007ab7ed / 007ac5fa), meshKind +0x84
			// (007ab889 / 007abf45 / 007ac613) and the sharedMesh static 009738b8 directly.
			friend class RenderNew::RenderScene;
			// INFERRED (access only): BrickMesh::appendBevelQuad 004dcaa0 reads the visibleGeometry vertex / normal arrays
			// (009738f0 / 009738fc) and texCoordArray (00973934) directly. A friend keeps the statics' private decoration.
			friend class ViewNew::BrickMesh;
			typedef G3D::Array<int> VertexList;
			static VertexList vertexRefCounts;
			static VertexList freeList;
			static G3D::MeshAlg::Geometry visibleGeometry;
			static G3D::Array<G3D::Vector2> texCoordArray;
			static G3D::Array<G3D::Vector3> tangentArray;
			static G3D::VAR vertexVAR, normalVAR, texCoordVAR, tangentVAR;
			static void computeAABounds(const std::vector<G3D::ReferenceCountedPointer<Chunk> >&, G3D::Vector3&, G3D::Vector3&); // 00547440
			static void makeVAR(); // 00548cb0
			static bool varDirty;
			static Ogre::MeshPtr sharedMesh; // inferred name; 009738b8, donor Mesh shared buffer
		public:
			static void flushVAR(); // INFERRED: donor name; inlined in CRobloxWnd::tryPaint 0045e910 (makeVAR, then VARs dirty)
			class Level : public G3D::ReferenceCountedObject
			{
				friend struct ::NativeViewNewLayout;
			public:
				G3D::Array<unsigned int> indexArray;     // +0x0c
				G3D::RenderDevice::Primitive primitive;  // +0x18
				bool dirty;                              // +0x1c
				int vertexStart;                         // +0x20 (-1)
				Ogre::RbxSubMesh* subMesh;               // +0x24

			public:
				Level(G3D::RenderDevice::Primitive primitive)  // 004dd2e0
					: primitive(primitive),
					  dirty(true),
					  vertexStart(-1),
					  subMesh(NULL)
				{
				}
				void invalidate();                       // inferred name; 005486e0
				// 00549610 (/Od, thiscall ret 8; name from its log string 0082cf70 "RBX makeHWSubMesh: should not be here"):
				// builds the Level's hardware index sub-mesh on sharedMesh through engine 0067c020 and the index bounds.
				// Body: native-classes/RenderBaseMeshLevelSubMesh.cpp (GeometryBuilder::createIndices: OgreRbx/GeometryCreate2008.h).
				void makeHWSubMesh(Ogre::GeometryBuilder* engine, Ogre::AxisAlignedBox& bounds);
				// 00549a50 (/Od, thiscall ret 8; only caller RenderScene::render 007ab9c7 with ecx = the detail Level and
				// (engine, &AxisAlignedBox local), taken when VisualEngine +0x7f5 is false (007ab2ea)): the software
				// counterpart of makeHWSubMesh. It names the sub-mesh with sprintf "m%d" from the counter 00973998, maps
				// the Level's indices to a compact vertex list, packs positions / normals / texture coordinates, picks 16-
				// or 32-bit indices from the engine accessor 0054acf0 (VisualEngine +0x7f4) and stores the result of
				// engine 0067c130 (createIndexed, ret 0x28) in subMesh +0x24, then sets the bounds and clears dirty.
				// 2007 analog: openrbx RenderLibNew Mesh::Level::FUN_00533160 (Ogre::VisualEngine* engine). The receiver is
				// VisualEngine: the same pointer is ecx of the VisualEngine +0x7f4 accessor. INFERRED: the name.
				// Body: native-classes/RenderBaseMeshLevelSubMesh.cpp.
				void makeSWSubMesh(Ogre::VisualEngine* engine, Ogre::AxisAlignedBox& bounds);
				virtual ~Level();                        // 005489b0
			};
			typedef G3D::ReferenceCountedPointer<Level> LevelRef;

			class ShadowSurface
			{
			public:
				G3D::Array<G3D::MeshAlg::Edge> edgeArray;          // +0x00
				G3D::Array<G3D::Vector3> faceNormalArray;          // +0x0c
				G3D::Array<G3D::MeshAlg::Face> faceArray;          // +0x18
				G3D::Array<G3D::Vector3> geometry;                 // +0x24
				G3D::ReferenceCountedPointer<Level> dropShadowGeometry; // +0x30
			public:
				ShadowSurface();                                   // 0054a9f0
				~ShadowSurface();
			};

		protected:
			G3D::Array<G3D::ReferenceCountedPointer<Level> > levels; // +0x0c
			ShadowSurface shadowSurface;                              // +0x18
		public:
			float debugBoundingRadius;                                // +0x4c
		protected:
			// Element types from the _Buy element sizes only (2 and 0xc bytes); the names describe that, the
			// RenderBase bodies that fill them are not recovered.
			std::vector<unsigned short> shadowIndices;                // +0x50 (0x18-byte VS2008 std::vector)
			std::vector<G3D::Vector3> shadowVertices;                 // +0x68
			Ogre::RbxSubMesh* subMesh;                                // +0x80
			int meshKind;                                             // +0x84

		protected:
			void computeShadowSurface(const LevelRef& level); // donor signature; 00548150
			// Original 0054aca0 multiplies detail by level count before clamping.
			int detailIndex(double detail) const
			{
				return G3D::iClamp((int)(levels.size() * detail), 0, levels.size() - 1);
			}

			static void updateGeometry(Ogre::GeometryBuilder*); // inferred name and receiver; 005493e0
			// 0054a920 (/Od, thiscall ret 4; caller RenderScene::render 007ab7fd when Mesh +0x80 is NULL): builds the
			// owned shadow sub-mesh +0x80 from shadowVertices / shadowIndices through engine 0067c130. 2007 analog:
			// openrbx RenderLibNew Mesh::FUN_005324e0. INFERRED: the name. Body: RenderBaseMeshLevelSubMesh.cpp.
			void makeShadowSubMesh(Ogre::GeometryBuilder* engine);
			static void initStatics(); // 00547f60; donor declaration, original call 005485f5.

			Mesh();                                                   // 00548570
		public:
			static G3D::ReferenceCountedPointer<Mesh> aggregate(const std::vector<G3D::ReferenceCountedPointer<Chunk> >&, G3D::CoordinateFrame&, float&); // 00547610
			virtual ~Mesh();                                          // 00548a90
			static void sendGeometry(const Level*, G3D::RenderDevice*); // 00548fe0
			static void beginRender(G3D::RenderDevice*, bool, bool);   // 00548ec0
			static void setShadowVertex(const G3D::Vector3&);          // 00548c60
			void computeDirectionalShadowVolume(const G3D::CoordinateFrame&, const G3D::Vector3&,
				G3D::Array<int>&, G3D::Array<G3D::Vector3>&, bool) const; // 00549050 (index type: AggregateChunk::renderShadows
				// passes shadowIndexArray, which it sends through sendIndices<int> 005029c0)
			static void endRender(G3D::RenderDevice*);                  // 00549030

			// Donor signature; 0053f828 calls 00548f80 with hidden return and float argument.
			const G3D::ReferenceCountedPointer<Level> detailLevel(float detail) const; // 00548f80
			G3D::ReferenceCountedPointer<Level> dropShadowMesh() const; // INFERRED: 00502a40 (donor Mesh::dropShadowMesh, hidden-return thiscall)

			static unsigned int allocVertex(unsigned int i, unsigned int count);   // 00547fc0
			// cdecl statics the LevelBuilder grid template calls (004fac10..: push 4 arguments, add esp 0x10 / 4)
			static unsigned int allocVertex(const G3D::Vector3& vertex, const G3D::Vector3& normal, const G3D::Vector2& tex, bool share); // 00548000
			static void freeVertex(unsigned int index);                               // 00548640

			// Bounds-checked visibleGeometry accessors (thiscall, `this` unused; throw std::exception "RBX Mesh::getVertex()
			// index out of range" / "RBX Mesh::getNormal() index out of range"). Original out-of-line copies 007a9c90 /
			// 007a9ce0 in the RenderScene image block (caller RenderScene::render 007ab0a0); bodies in
			// native-classes/RenderBaseMeshAccessors.cpp.
			const G3D::Vector3& getVertex(int index) const;                           // 007a9c90
			const G3D::Vector3& getNormal(int index) const;                           // 007a9ce0
			// INFERRED: names. RenderScene::render 007ab0a0 is exact only when these fields go through inline accessors.
			const G3D::Array<LevelRef>& getLevels() const { return levels; }
			int getLevelCount() const { return levels.size(); }
			bool hasShadowSubMesh() const { return subMesh != 0; }
			Ogre::RbxSubMesh* getShadowSubMesh() const { return subMesh; }
			int getMeshKind() const { return meshKind; }
		public:
			void* sub_0054a9c0(unsigned int flags);   // INFERRED: 0054a9c0, placeholder name (identity tier), body byte-proved (Inferred_0054a9c0.cpp)
		};
	}
}
