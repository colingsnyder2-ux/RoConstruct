// =============================================================================
// _tmp_rc_inc_post_7896_inc_post_8746_19.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rbxview/_tmp_rc_inc_post_7896_inc_post_8746_19.cpp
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

//   2. The limb factory 004e54e0 is only an INFERRED free function in ViewNewBrickCacheRecovery2008.cpp
#undef OGRE_NONCLIENT_BUILD
#define NOMINMAX
#define NATIVE_HUMANOID2008_DONOR_CONNECTOR
#include <winsock2.h>
#include "util/NativeContentProvider.h"   // first: renames the donor ContentProvider (ViewNewSurfaceMaterial2008.cpp pattern)
#include "ViewNew/PartChunk.h"
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/SpecialShape.h"
#include "v8datamodel/ModelInstance.h"
#include "v8datamodel/Clothing.h"
#include "humanoid/Humanoid2008.h"
#include "ViewNew/SphereMesh.h"
#include "ViewNew/PBBMesh.h"
#include "ViewNew/CylinderMesh.h"
#include "ViewNew/HeadMesh.h"
#include "ViewNew/TorsoMesh.h"
#include "ViewNew/WedgeMesh.h"
#include "ViewNew/BrickMesh.h"
#include "ViewNew/FileMesh.h"
#include <cmath>

// Pending guard: define to compile the parked draft once blockers 1-5 above are resolved in their owning headers.
#ifdef NATIVE_PARTMESH_PENDING
namespace RBX
{
	namespace ViewNew
	{
		// INFERRED: SurfaceType -> RenderSurfaceType switch inlined six times (jump tables 004f0280..004f02d0).
		static inline RenderSurfaceType toRenderSurfaceType(SurfaceType surfaceType)
		{
			switch (surfaceType)
			{
			case 1: return STUDS;
			case 2: return INLET;
			case 3: return WELD;
			case 4: return GLUE;
			default: return FLAT;
			}
		}

		static inline float maxf(float a, float b)
		{
			return a > b ? a : b;
		}

		void Part::updateMesh()
		{
			RenderSurfaceTypes surfaces;
			for (int face = 0; face < 6; face++)   // unrolled in the bytes (NormalId 0..5)
				surfaces.setSurfaceType((NormalId)face, toRenderSurfaceType(partInstance->getSurfaces()[(NormalId)face].getSurfaceType()));

			G3D::Vector3 size = partInstance->getPartSizeXml();

			if (usesMegaTexture())
			{
				Instance* parent = partInstance->getParent();
				Clothing* clothing = NULL;
				Humanoid* humanoid = NULL;
				if (parent)
				{
					ModelInstance* model = dynamic_cast<ModelInstance*>(parent);
					clothing = model ? model->findModifierOfType<Clothing>() : NULL;   // 004e7ff0
					humanoid = Humanoid::modelIsCharacter(parent);
				}
				if (parent && clothing && humanoid)
				{
					ContentId pants;
					ContentId shirt;
					if (const Instances* children = parent->getChildren())
					{
						for (Instances::const_iterator it = children->begin(); it != children->end(); it++)
						{
							if (Clothing* c = dynamic_cast<Clothing*>(it->get()))
							{
								if (pants.isNull() && !c->getOutfit1().isNull())
									pants = c->getOutfit1();
								if (shirt.isNull() && !c->getOutfit2().isNull())
									shirt = c->getOutfit2();
							}
						}
					}

					PartInstance* part = partInstance.get();
					bool special =
						(part == humanoid->getTorso() && (!pants.isNull() || !shirt.isNull())) ||
						(part == humanoid->getLeftArm() && !shirt.isNull()) ||
						(part == humanoid->getRightArm() && !shirt.isNull()) ||
						(part == humanoid->getLeftLeg() && !pants.isNull()) ||
						(part == humanoid->getRightLeg() && !pants.isNull());
					if (special)
					{
						const float scale = 0.0063725486f;   // 00826fd8
						if (part == humanoid->getTorso())
							mesh = BrickMesh::createCharacter(
								size,
								RenderSurfaceTypes(),
								partInstance->getColor(),
								torsoFaces,
								characterRegions,
								torsoTemplate,
								scale);
						else if (part == humanoid->getLeftArm())
							mesh = BrickMesh::createCharacter(
								size,
								RenderSurfaceTypes(),
								partInstance->getColor(),
								leftArmFaces,
								characterRegions,
								leftArmTemplate,
								scale);
						else if (part == humanoid->getRightArm())
							mesh = BrickMesh::createCharacter(
								size,
								RenderSurfaceTypes(),
								partInstance->getColor(),
								rightArmFaces,
								characterRegions,
								rightArmTemplate,
								scale);
						else if (part == humanoid->getLeftLeg())
							mesh = BrickMesh::createCharacter(
								size,
								RenderSurfaceTypes(),
								partInstance->getColor(),
								leftLegFaces,
								characterRegions,
								leftLegTemplate,
								scale);
						else if (part == humanoid->getRightLeg())
							mesh = BrickMesh::createCharacter(
								size,
								RenderSurfaceTypes(),
								partInstance->getColor(),
								rightLegFaces,
								characterRegions,
								rightLegTemplate,
								scale);
					}
					else
					{
						mesh = BrickMesh::create(size, surfaces, partInstance->getColor());
					}
				}
				else
				{
					mesh = BrickMesh::create(size, surfaces, partInstance->getColor());
				}
			}
			else if (!specialShape)
			{
				switch (partInstance->getPartType())
				{
				case 0: mesh = SphereMesh::create(size, surfaces); break;
				case 1: mesh = PBBMesh::create(size, surfaces); break;
				case 2: mesh = CylinderAlongXMesh::create(size, surfaces); break;
				}
			}
			else
			{
				const G3D::Vector3& scale = specialShape->getScale();
				size.x = scale.x * size.x;
				size.y = scale.y * size.y;
				size.z = scale.z * size.z;
				switch (specialShape->getMeshType())
				{
				case 2: mesh = WedgeMesh::create(size, surfaces); break;
				case 0: mesh = HeadMesh::create(size, surfaces); break;
				case 1: mesh = TorsoMesh::create(size, surfaces); break;
				case 3: mesh = SphereMesh::create(size, surfaces); break;
				case 4: mesh = CylinderAlongXMesh::create(size, surfaces); break;
				case 6: mesh = PBBMesh::create(size, surfaces); break;
				case 5: mesh = FileMesh::create(ServiceProvider::create<ContentProvider>(partInstance.get()), size, specialShape->getMeshId()); break;
				}
			}

			float s2 = (float)sqrt(2.0);
			float ax = fabs(size.x), ay = fabs(size.y), az = fabs(size.z);
			radius = s2 * maxf(maxf(ax, ay), az) * 0.5f;
		}
	}
}
#endif // NATIVE_PARTMESH_PENDING
