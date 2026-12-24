// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#undef OGRE_NONCLIENT_BUILD
#define NOMINMAX
#include <winsock2.h>
#include "util/NativeContentProvider.h"
#include "ViewNew/PartChunk.h"
#include "v8tree/Service.h"
#include "RenderLib/ViewBase2008.h"
#include "RenderLib/Material2008.h"
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/Decal.h"
#include "RbxGraphics/TextureProxyBase2008.h"
// INFERRED: inline accessors from 004f0390 and 004f0605; Mesh member access from 004f0511.
#undef OGRE_NONCLIENT_BUILD
#define NOMINMAX
#include "v8datamodel/SpecialShape.h"
#include "ViewNew/SphereMesh.h"
#include "ViewNew/PBBMesh.h"
#include "ViewNew/CylinderMesh.h"
#include "ViewNew/HeadMesh.h"
#include "ViewNew/TorsoMesh.h"
#include "ViewNew/WedgeMesh.h"
#include <cmath>

namespace RBX
{
	namespace ViewNew
	{
		static inline float maxf(float a, float b)
		{
			return a > b ? a : b;
		}

		void Decal::updateMesh()
		{
			if (!partInstance)
				return;
			G3D::Vector3 size = partInstance->getPartSizeXml();
			if (specialShape)
			{
				const G3D::Vector3& scale = specialShape->getScale();
				size.x = scale.x * size.x;
				size.y = scale.y * size.y;
				size.z = scale.z * size.z;
			}
			if (!specialShape)
			{
				switch (partInstance->getPartType())
				{
				case 0:
					mesh = SphereMesh::createDecal(size, decal->getFace());
					break;
				case 1:
					mesh = PBBMesh::createDecal(size, decal->getFace());
					break;
				case 2:
					mesh = CylinderAlongXMesh::createDecal(size, decal->getFace());
					break;
				}
			}
			else
			{
				switch (specialShape->getMeshType())
				{
				case 2:
					mesh = WedgeMesh::createDecal(size, decal->getFace());
					break;
				case 0:
					mesh = HeadMesh::createDecal(size, decal->getFace());
					break;
				case 1:
					mesh = TorsoMesh::createDecal(size, decal->getFace());
					break;
				case 3:
					mesh = SphereMesh::createDecal(size, decal->getFace());
					break;
				case 4:
					mesh = CylinderAlongXMesh::createDecal(size, decal->getFace());
					break;
				case 6:
					mesh = PBBMesh::createDecal(size, decal->getFace());
					break;
				}
			}
			float s2 = (float)sqrt(2.0);
			float ax = fabs(size.x), ay = fabs(size.y), az = fabs(size.z);
			float d = s2 * maxf(maxf(ax, ay), az);
			radius = d * 0.5f;
			if (mesh.getPointer())
				mesh->meshKind = 4;
		}

		void Texture::updateMesh()
		{
			if (!partInstance)
				return;
			G3D::Vector3 size = partInstance->getPartSizeXml();
			if (specialShape)
			{
				const G3D::Vector3& scale = specialShape->getScale();
				size.x = scale.x * size.x;
				size.y = scale.y * size.y;
				size.z = scale.z * size.z;
			}
			if (!specialShape)
			{
				switch (partInstance->getPartType())
				{
				case 0:
					mesh = SphereMesh::createTexture(size, decal->getFace(), decal->getStudsPerTile());
					break;
				case 1:
					mesh = PBBMesh::createTexture(size, decal->getFace(), decal->getStudsPerTile());
					break;
				case 2:
					mesh = CylinderAlongXMesh::createTexture(size, decal->getFace(), decal->getStudsPerTile());
					break;
				}
			}
			else
			{
				switch (specialShape->getMeshType())
				{
				case 2:
					mesh = WedgeMesh::createTexture(size, decal->getFace(), decal->getStudsPerTile());
					break;
				case 0:
					mesh = HeadMesh::createTexture(size, decal->getFace(), decal->getStudsPerTile());
					break;
				case 1:
					mesh = TorsoMesh::createTexture(size, decal->getFace(), decal->getStudsPerTile());
					break;
				case 3:
					mesh = SphereMesh::createTexture(size, decal->getFace(), decal->getStudsPerTile());
					break;
				case 4:
					mesh = CylinderAlongXMesh::createTexture(size, decal->getFace(), decal->getStudsPerTile());
					break;
				case 6:
					mesh = PBBMesh::createTexture(size, decal->getFace(), decal->getStudsPerTile());
					break;
				}
			}
			float s2 = (float)sqrt(2.0);
			float ax = fabs(size.x), ay = fabs(size.y), az = fabs(size.z);
			float d = s2 * maxf(maxf(ax, ay), az);
			radius = d * 0.5f;
		}

	}
}

// INFERRED: descriptive helper/global names, target calls 00551730/00551920 and float relocation.
extern RBX::RenderBase::MaterialBase* createPartMaterial();
extern RBX::TextureProxyBase* createPartTexture(G3D::TextureManager*, const std::string&, bool);
// INFERRED: original Decal::getMaterial reads writable global 0x009326f8 (confirmed by original data-reference scan).
extern "C" float g_009326f8;

namespace RBX
{
	namespace ViewNew
	{
		G3D::ReferenceCountedPointer<RenderBase::MaterialBase> Texture::getMaterial()
		{
			ContentProvider::Status status;
			try
			{
				if (materialInvalid)
				{
					std::string filename;
					if ((ServiceProvider::find<ContentProvider>(partInstance.get())
					            ->requestContentFile(decal->getTexture(), &status, filename),
					        status == 1))
					{
						material = createPartMaterial();
						TextureProxyBase* texture = createPartTexture(view->textureManager.get(), filename, true);
						// INFERRED: original loads PartInstance +0x328; semantic field name unconfirmed.
						float transparency = partInstance->getAlphaModifier();
						material->appendLevel(TextureProxyBaseRef(texture), G3D::Color3::WHITE, decal->getSpecular(),
						    decal->getShiny(), 0.0f, 1.0f - transparency);
						texture->setFloatProperty(g_009326f8);
						materialInvalid = false;
					}
				}
			}
			catch (...)
			{
			}
			return material;
		}

	}
}
