// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast
#include "ViewNew/TorsoMesh.h"
#include "ViewNew/QuadVolumeFace.h"
#include "util/GuidRegistry.h"

namespace RBX
{
	namespace ViewNew
	{
		class DeformFrontBack
		{
			const float inset;
			const float shoulderInset;

		public:
			DeformFrontBack(float inset, float shoulderInset) : inset(inset), shoulderInset(shoulderInset) {}

			void operator()(
			    G3D::Vector3& vertex, G3D::Vector3&, G3D::Vector2& tex, const G3D::Vector3&, const G3D::Vector2int16&)
			{
				if (vertex.x > 0)
					vertex.x -= inset;
				else
					vertex.x += inset;
				if (vertex.y > 0)
				{
					vertex.y -= inset;
					if (vertex.x > 0)
					{
						vertex.x -= shoulderInset;
						tex.x -= shoulderInset;
					}
					else
					{
						vertex.x += shoulderInset;
						tex.x += shoulderInset;
					}
				}
				else
					vertex.y += inset;
			}
		};

		class DeformSide
		{
			const float inset;
			const float shoulderInset;

		public:
			DeformSide(float inset, float shoulderInset) : inset(inset), shoulderInset(shoulderInset) {}

			void operator()(
			    G3D::Vector3& vertex, G3D::Vector3&, G3D::Vector2&, const G3D::Vector3&, const G3D::Vector2int16&)
			{
				if (vertex.x > 0)
					vertex.x -= inset;
				else
					vertex.x += inset;
				if (vertex.y > 0)
				{
					vertex.y -= inset;
					vertex.z -= shoulderInset;
				}
				else
					vertex.y += inset;
			}
		};

		class DeformTop
		{
			const float inset;
			const float shoulderInset;

		public:
			DeformTop(float inset, float shoulderInset) : inset(inset), shoulderInset(shoulderInset) {}

			void operator()(
			    G3D::Vector3& vertex, G3D::Vector3&, G3D::Vector2& tex, const G3D::Vector3&, const G3D::Vector2int16&)
			{
				if (vertex.x > 0)
				{
					vertex.x -= inset + shoulderInset;
					tex.x -= shoulderInset;
				}
				else
				{
					vertex.x += inset + shoulderInset;
					tex.x += shoulderInset;
				}
				if (vertex.y > 0)
					vertex.y -= inset;
				else
					vertex.y += inset;
			}
		};

		template<>
		void LevelBuilder::buildFace<NORM_X, DeformSide>(DeformSide function, G3D::Rect2D rect, const float depth,
		    G3D::Vector2 textureOrigin, G3D::Vector2 textureExtent, const int axis, G3D::Vector2int16 divisions)
		{
			const G3D::Vector3 size = G3D::abs(faceToObject<NORM_X>(halfSize));

			G3D::Vector2 positionStep((rect.x1() - rect.x0()) / divisions.x, (rect.y1() - rect.y0()) / divisions.y);
			G3D::Vector2 textureStep(textureExtent.x / divisions.x, textureExtent.y / divisions.y);

			unsigned int count = (divisions.x + 1) * (divisions.y + 1);
			unsigned int* vertices = new unsigned int[count];

			float x = rect.x0();
			float u = textureOrigin.x;
			for (int i = 0; i <= divisions.x; ++i)
			{
				float y = rect.y0();
				float v = textureOrigin.y;
				for (int j = 0; j <= divisions.y; ++j)
				{
					G3D::Vector3 position(x, y, depth);
					G3D::Vector2 texCoord;
					texCoord[1 - axis] = u;
					texCoord[axis] = v;
					G3D::Vector3 normal(0.0f, 0.0f, 1.0f);

					function(position, normal, texCoord, size, G3D::Vector2int16(i, j));

					if (textureExtent == G3D::Vector2::zero())
						texCoord = textureOrigin;

					const G3D::Vector2 tex = texCoord * 0.5f;
					const G3D::Vector3 objectNormal = uvwToObject<NORM_X>(normal);
					const G3D::Vector3 objectPosition = uvwToObject<NORM_X>(position);
					vertices[(divisions.y + 1) * i + j] =
					    RenderBase::Mesh::allocVertex(objectPosition, objectNormal, tex, true);

					y += positionStep.y;
					v += textureStep.y;
				}
				x += positionStep.x;
				u += textureStep.x;
			}

			for (int i = 0; i < divisions.x; ++i)
			{
				for (int j = 0; j < divisions.y; ++j)
				{
					int k = (divisions.y + 1) * i + j;
					int l = k + divisions.y;
					appendQuadFromVertexIndices(vertices[k + 1], vertices[k], vertices[l + 1], vertices[l + 2]);
				}
			}

			for (unsigned int i = 0; i < count; ++i)
				RenderBase::Mesh::freeVertex(vertices[i]);

			delete[] vertices;
		}

		template<>
		void LevelBuilder::buildFace<NORM_Y, DeformTop>(DeformTop function, G3D::Rect2D rect, const float depth,
		    G3D::Vector2 textureOrigin, G3D::Vector2 textureExtent, const int axis, G3D::Vector2int16 divisions)
		{
			const G3D::Vector3 size = G3D::abs(faceToObject<NORM_Y>(halfSize));

			G3D::Vector2 positionStep((rect.x1() - rect.x0()) / divisions.x, (rect.y1() - rect.y0()) / divisions.y);
			G3D::Vector2 textureStep(textureExtent.x / divisions.x, textureExtent.y / divisions.y);

			unsigned int count = (divisions.x + 1) * (divisions.y + 1);
			unsigned int* vertices = new unsigned int[count];

			float x = rect.x0();
			float u = textureOrigin.x;
			for (int i = 0; i <= divisions.x; ++i)
			{
				float y = rect.y0();
				float v = textureOrigin.y;
				for (int j = 0; j <= divisions.y; ++j)
				{
					G3D::Vector3 position(x, y, depth);
					G3D::Vector2 texCoord;
					texCoord[1 - axis] = u;
					texCoord[axis] = v;
					G3D::Vector3 normal(0.0f, 0.0f, 1.0f);

					function(position, normal, texCoord, size, G3D::Vector2int16(i, j));

					if (textureExtent == G3D::Vector2::zero())
						texCoord = textureOrigin;

					const G3D::Vector2 tex = texCoord * 0.5f;
					const G3D::Vector3 objectNormal = uvwToObject<NORM_Y>(normal);
					const G3D::Vector3 objectPosition = uvwToObject<NORM_Y>(position);
					vertices[(divisions.y + 1) * i + j] =
					    RenderBase::Mesh::allocVertex(objectPosition, objectNormal, tex, true);

					y += positionStep.y;
					v += textureStep.y;
				}
				x += positionStep.x;
				u += textureStep.x;
			}

			for (int i = 0; i < divisions.x; ++i)
			{
				for (int j = 0; j < divisions.y; ++j)
				{
					int k = (divisions.y + 1) * i + j;
					int l = k + divisions.y;
					appendQuadFromVertexIndices(vertices[k + 1], vertices[k], vertices[l + 1], vertices[l + 2]);
				}
			}

			for (unsigned int i = 0; i < count; ++i)
				RenderBase::Mesh::freeVertex(vertices[i]);

			delete[] vertices;
		}

		template<>
		void LevelBuilder::buildFace<NORM_Z, DeformFrontBack>(DeformFrontBack function, G3D::Rect2D rect,
		    const float depth, G3D::Vector2 textureOrigin, G3D::Vector2 textureExtent, const int axis,
		    G3D::Vector2int16 divisions)
		{
			const G3D::Vector3 size = G3D::abs(faceToObject<NORM_Z>(halfSize));

			G3D::Vector2 positionStep((rect.x1() - rect.x0()) / divisions.x, (rect.y1() - rect.y0()) / divisions.y);
			G3D::Vector2 textureStep(textureExtent.x / divisions.x, textureExtent.y / divisions.y);

			unsigned int count = (divisions.x + 1) * (divisions.y + 1);
			unsigned int* vertices = new unsigned int[count];

			float x = rect.x0();
			float u = textureOrigin.x;
			for (int i = 0; i <= divisions.x; ++i)
			{
				float y = rect.y0();
				float v = textureOrigin.y;
				for (int j = 0; j <= divisions.y; ++j)
				{
					G3D::Vector3 position(x, y, depth);
					G3D::Vector2 texCoord;
					texCoord[1 - axis] = u;
					texCoord[axis] = v;
					G3D::Vector3 normal(0.0f, 0.0f, 1.0f);

					function(position, normal, texCoord, size, G3D::Vector2int16(i, j));

					if (textureExtent == G3D::Vector2::zero())
						texCoord = textureOrigin;

					const G3D::Vector2 tex = texCoord * 0.5f;
					const G3D::Vector3 objectNormal = uvwToObject<NORM_Z>(normal);
					const G3D::Vector3 objectPosition = uvwToObject<NORM_Z>(position);
					vertices[(divisions.y + 1) * i + j] =
					    RenderBase::Mesh::allocVertex(objectPosition, objectNormal, tex, true);

					y += positionStep.y;
					v += textureStep.y;
				}
				x += positionStep.x;
				u += textureStep.x;
			}

			for (int i = 0; i < divisions.x; ++i)
			{
				for (int j = 0; j < divisions.y; ++j)
				{
					int k = (divisions.y + 1) * i + j;
					int l = k + divisions.y;
					appendQuadFromVertexIndices(vertices[k + 1], vertices[k], vertices[l + 1], vertices[l + 2]);
				}
			}

			for (unsigned int i = 0; i < count; ++i)
				RenderBase::Mesh::freeVertex(vertices[i]);

			delete[] vertices;
		}

		template<>
		void LevelBuilder::buildFace<NORM_X_NEG, DeformSide>(DeformSide function, G3D::Rect2D rect, const float depth,
		    G3D::Vector2 textureOrigin, G3D::Vector2 textureExtent, const int axis, G3D::Vector2int16 divisions)
		{
			const G3D::Vector3 size = G3D::abs(faceToObject<NORM_X_NEG>(halfSize));

			G3D::Vector2 positionStep((rect.x1() - rect.x0()) / divisions.x, (rect.y1() - rect.y0()) / divisions.y);
			G3D::Vector2 textureStep(textureExtent.x / divisions.x, textureExtent.y / divisions.y);

			unsigned int count = (divisions.x + 1) * (divisions.y + 1);
			unsigned int* vertices = new unsigned int[count];

			float x = rect.x0();
			float u = textureOrigin.x;
			for (int i = 0; i <= divisions.x; ++i)
			{
				float y = rect.y0();
				float v = textureOrigin.y;
				for (int j = 0; j <= divisions.y; ++j)
				{
					G3D::Vector3 position(x, y, depth);
					G3D::Vector2 texCoord;
					texCoord[1 - axis] = u;
					texCoord[axis] = v;
					G3D::Vector3 normal(0.0f, 0.0f, 1.0f);

					function(position, normal, texCoord, size, G3D::Vector2int16(i, j));

					if (textureExtent == G3D::Vector2::zero())
						texCoord = textureOrigin;

					const G3D::Vector2 tex = texCoord * 0.5f;
					const G3D::Vector3 objectNormal = uvwToObject<NORM_X_NEG>(normal);
					const G3D::Vector3 objectPosition = uvwToObject<NORM_X_NEG>(position);
					vertices[(divisions.y + 1) * i + j] =
					    RenderBase::Mesh::allocVertex(objectPosition, objectNormal, tex, true);

					y += positionStep.y;
					v += textureStep.y;
				}
				x += positionStep.x;
				u += textureStep.x;
			}

			for (int i = 0; i < divisions.x; ++i)
			{
				for (int j = 0; j < divisions.y; ++j)
				{
					int k = (divisions.y + 1) * i + j;
					int l = k + divisions.y;
					appendQuadFromVertexIndices(vertices[k + 1], vertices[k], vertices[l + 1], vertices[l + 2]);
				}
			}

			for (unsigned int i = 0; i < count; ++i)
				RenderBase::Mesh::freeVertex(vertices[i]);

			delete[] vertices;
		}

		template<>
		void LevelBuilder::buildFace<NORM_Z_NEG, DeformFrontBack>(DeformFrontBack function, G3D::Rect2D rect,
		    const float depth, G3D::Vector2 textureOrigin, G3D::Vector2 textureExtent, const int axis,
		    G3D::Vector2int16 divisions)
		{
			const G3D::Vector3 size = G3D::abs(faceToObject<NORM_Z_NEG>(halfSize));

			G3D::Vector2 positionStep((rect.x1() - rect.x0()) / divisions.x, (rect.y1() - rect.y0()) / divisions.y);
			G3D::Vector2 textureStep(textureExtent.x / divisions.x, textureExtent.y / divisions.y);

			unsigned int count = (divisions.x + 1) * (divisions.y + 1);
			unsigned int* vertices = new unsigned int[count];

			float x = rect.x0();
			float u = textureOrigin.x;
			for (int i = 0; i <= divisions.x; ++i)
			{
				float y = rect.y0();
				float v = textureOrigin.y;
				for (int j = 0; j <= divisions.y; ++j)
				{
					G3D::Vector3 position(x, y, depth);
					G3D::Vector2 texCoord;
					texCoord[1 - axis] = u;
					texCoord[axis] = v;
					G3D::Vector3 normal(0.0f, 0.0f, 1.0f);

					function(position, normal, texCoord, size, G3D::Vector2int16(i, j));

					if (textureExtent == G3D::Vector2::zero())
						texCoord = textureOrigin;

					const G3D::Vector2 tex = texCoord * 0.5f;
					const G3D::Vector3 objectNormal = uvwToObject<NORM_Z_NEG>(normal);
					const G3D::Vector3 objectPosition = uvwToObject<NORM_Z_NEG>(position);
					vertices[(divisions.y + 1) * i + j] =
					    RenderBase::Mesh::allocVertex(objectPosition, objectNormal, tex, true);

					y += positionStep.y;
					v += textureStep.y;
				}
				x += positionStep.x;
				u += textureStep.x;
			}

			for (int i = 0; i < divisions.x; ++i)
			{
				for (int j = 0; j < divisions.y; ++j)
				{
					int k = (divisions.y + 1) * i + j;
					int l = k + divisions.y;
					appendQuadFromVertexIndices(vertices[k + 1], vertices[k], vertices[l + 1], vertices[l + 2]);
				}
			}

			for (unsigned int i = 0; i < count; ++i)
				RenderBase::Mesh::freeVertex(vertices[i]);

			delete[] vertices;
		}

		void TorsoBuilder::buildRight(Purpose purpose)
		{
			buildFace<NORM_X>(DeformSide(bevel, shoulderInset), G3D::Vector2int16(1, 1), purpose);
		}

		void TorsoBuilder::buildTop(Purpose purpose)
		{
			buildFace<NORM_Y>(DeformTop(bevel, shoulderInset), G3D::Vector2int16(1, 1), purpose);
		}

		void TorsoBuilder::buildBack(Purpose purpose)
		{
			buildFace<NORM_Z>(DeformFrontBack(bevel, shoulderInset), G3D::Vector2int16(1, 1), purpose);
		}

		void TorsoBuilder::buildLeft(Purpose purpose)
		{
			buildFace<NORM_X_NEG>(DeformSide(bevel, shoulderInset), G3D::Vector2int16(1, 1), purpose);
		}

		void TorsoBuilder::buildBottom(Purpose purpose)
		{
			buildFace<NORM_Y_NEG>(*this, 1, 1, purpose);
		}

		void TorsoBuilder::buildFront(Purpose purpose)
		{
			buildFace<NORM_Z_NEG>(DeformFrontBack(bevel, shoulderInset), G3D::Vector2int16(1, 1), purpose);
		}

		static const float bevel = 0.065f; // 008270f8

		TorsoMesh::TorsoMesh(const G3D::Vector3& size, RenderSurfaceTypes surfaceTypes)
		{
			float shoulderInset = size.z * 0.3f;
			levels.push_back(new RenderBase::Mesh::Level(G3D::RenderDevice::QUADS));

			TorsoBuilder builder(levels.last(), size, surfaceTypes, 0.0f, shoulderInset);
			builder.build(LevelBuilder::Surface);
		}

		TorsoMesh::TorsoMesh(const G3D::Vector3& size, NormalId decalFace)
		{
			float shoulderInset = size.z * 0.3f;
			G3D::ReferenceCountedPointer<RenderBase::Mesh::Level> level =
			    new RenderBase::Mesh::Level(G3D::RenderDevice::QUADS);
			levels.push_back(level);

			TorsoBuilder builder(level, size, RenderSurfaceTypes(), bevel, shoulderInset);
			builder.buildFace(decalFace, LevelBuilder::Decal);
		}

		TorsoMesh::TorsoMesh(const G3D::Vector3& size, NormalId textureFace, const G3D::Vector2& studsPerTile)
		{
			float shoulderInset = size.z * 0.3f;
			G3D::ReferenceCountedPointer<RenderBase::Mesh::Level> level =
			    new RenderBase::Mesh::Level(G3D::RenderDevice::QUADS);
			levels.push_back(level);

			TorsoBuilder builder(level, size, RenderSurfaceTypes(), bevel, shoulderInset);
			builder.textureScale = mapToUvw_Legacy(size, textureFace).xy() * 2.0f / studsPerTile;

			builder.buildFace(textureFace, LevelBuilder::Decal);
		}
	}
}

#pragma float_control(precise, on, push)
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)

// INFERRED: all callees are raw externs; the registry layout is read from the disassembly only.
struct Vec3
{
	float x, y, z;
};

struct Vec2
{
	float x, y;
};

struct TorsoKey
{
	Vec3 v;
	int normalId;
	Vec2 uv;
};

struct Registry
{
	char pad[0x10];
	char mutex[0x2c]; // lock object at +0x10
	char map[1];      // map at +0x3c
};

extern "C" void __cdecl fn_004d9870();
extern "C" int __fastcall fn_004e8720(void* self, int unusedEdx, int a1, int a2);
extern "C" int __fastcall fn_004ea000(void* self, int unusedEdx, int a1);
extern "C" void* __fastcall fn_004fa880(void* self, int unusedEdx, const Vec3* a, int n, const Vec2* b);
extern "C" void __fastcall fn_00598fa0(void* self, int unusedEdx, void* p);

extern Registry* g_torsoRegistry; // 0x972730
extern long g_torsoRegistryOnce;  // 0x972748

struct Lock
{
	void* m;

	explicit Lock(void* mm) : m(mm) { ((RBX::GuidRegistryMutex*)m)->lock(); }

	~Lock() { ((RBX::GuidRegistryMutex*)m)->unlock(); }
};

extern "C" void* fn_004ee8b0(const Vec3* pos, int normalId, const Vec2* uv)
{
	boost::call_once(fn_004d9870, g_torsoRegistryOnce);
	Registry* r = g_torsoRegistry;
	Lock lock(r->mutex);

	TorsoKey key;
	key.v = *pos;
	key.normalId = normalId;
	key.uv = *uv;

	void* map = r->map;
	int found = 0;
	fn_004e8720(map, 0, (int)&found, (int)&key);
	int end = *(int*)((char*)map + 0x18);

	if (found == end)
	{
		void* mem = (void*)::operator new(0x8c);
		void* mesh = mem ? fn_004fa880(mem, 0, pos, normalId, uv) : 0;
		int slot = fn_004ea000(map, 0, (int)&key);
		fn_00598fa0((void*)slot, 0, mesh);
		return mesh;
	}
	return *(void**)(found + 0x24);
}
#pragma float_control(pop)
