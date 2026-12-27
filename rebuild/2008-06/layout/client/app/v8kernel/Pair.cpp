// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#undef OGRE_NONCLIENT_BUILD
#define NOMINMAX
#include <windows.h>
#include <map>
#include <boost/thread/once.hpp>
#include <boost/thread/recursive_mutex.hpp>
#include "v8datamodel/BrickColor.h"
#include "RbxGraphics/TextureProxyBase2008.h"
#include "RenderLib/Material2008.h"
#include "RbxGraphics/AdornRbxGfx2008.h"
#include "util/GuidRegistry.h"
#include <memory>
#include <OgreQuaternion.h>
#include <set>
#include <vector>
#include <OgreConvexBody.h> // ConvexBody::getPolygonCount (00546320)
#include <deque>
#include <G3D/AtomicInt32.h>
#include <G3D/ReferenceCount.h>
#include "v8world/GeoPair2008.h"

namespace G3D
{
	class TextureManager;
}

// Unit-local declaration of RBX::ViewNew::MaterialFactory: the union of the two profile copies
// materialfactory-surfaces/ViewNew/MaterialFactory2008.h (layout, ctor, getSurfacesTexture) and
// partmaterial-profile/ViewNew/MaterialFactory2008.h (Attributes, getMegaMaterial, getMaterial), member for member
// as those headers declare them. Each copy lacks the other's members, so neither can be included here. Proposal:
// merge both into ViewNew/MaterialFactory2008.h and include it instead.
namespace RBX
{
	namespace RenderBase
	{
		MaterialBase* createMaterial();
	}

	namespace ViewNew
	{
		class MaterialFactory
		{
			G3D::ReferenceCountedPointer<TextureProxyBase> megaTexture;
			G3D::ReferenceCountedPointer<TextureProxyBase> surfacesTexture;
			G3D::ReferenceCountedPointer<TextureProxyBase> fileMeshTexture;
			G3D::ReferenceCountedPointer<RenderBase::MaterialBase> fileMeshMaterial;

		public:
			// INFERRED: 12-byte material-cache key used by the 2008 comparator.
			struct Attributes
			{
				BrickColor color;
				float transparency;
				float reflectance;
				bool operator<(const Attributes& other) const;
			};

			// INFERRED: 004d9aa3 passes textureManager to constructor 004f0920.
			MaterialFactory(G3D::TextureManager*);
			~MaterialFactory();                                                                            // 004d7460
			G3D::ReferenceCountedPointer<RenderBase::MaterialBase> getMegaMaterial(Attributes attributes); // 004f1a60
			G3D::ReferenceCountedPointer<RenderBase::MaterialBase> getMaterial(Attributes attributes);     // 004f1c60
			G3D::ReferenceCountedPointer<TextureProxyBase> getSurfacesTexture(G3D::Color3 tint);
		};

		static float specular = 0.9f;
		static float shiny = 50.0f;

		namespace
		{
			typedef std::map<MaterialFactory::Attributes, G3D::WeakReferenceCountedPointer<RenderBase::MaterialBase> >
			    Database;

			struct Databases
			{
				Database database;
				Database megaDatabase;
				boost::recursive_mutex mutex;
			};

			Databases* databases;                             // 00972880
			boost::once_flag databasesFlag = BOOST_ONCE_INIT; // 00972884

			void initDatabases()
			{
				databases = new Databases;
			}

			// Atomic weak->strong lock: prevents G3D WeakReferenceCountedPointer::createStrongPtr()
			// from resurrecting a dying MaterialBase (refCount == 0) during Reset/render race.
			G3D::ReferenceCountedPointer<RenderBase::MaterialBase> tryLockWeak(
			    G3D::WeakReferenceCountedPointer<RenderBase::MaterialBase>& weak)
			{
				RenderBase::MaterialBase* volatile* pSlot =
				    reinterpret_cast<RenderBase::MaterialBase* volatile*>(reinterpret_cast<char*>(&weak) + 4);
				RenderBase::MaterialBase* raw = *pSlot;
				if (!raw)
					return G3D::ReferenceCountedPointer<RenderBase::MaterialBase>();
				volatile long* rc = reinterpret_cast<volatile long*>(reinterpret_cast<char*>(raw) + 4);
				for (;;)
				{
					long c = *rc;
					if (c <= 0)
					{
						for (int i = 0; i < 4000 && *pSlot == raw; ++i)
							Sleep(0);
						return G3D::ReferenceCountedPointer<RenderBase::MaterialBase>();
					}
					if (InterlockedCompareExchange(rc, c + 1, c) == c)
					{
						G3D::ReferenceCountedPointer<RenderBase::MaterialBase> out(raw);
						InterlockedDecrement(rc);
						return out;
					}
				}
			}
		}

		G3D::ReferenceCountedPointer<TextureProxyBase> MaterialFactory::getSurfacesTexture(G3D::Color3 tint)
		{
			TextureProxyBaseRef base;
			return surfacesTexture->shade(tint, base);
		}

		G3D::ReferenceCountedPointer<RenderBase::MaterialBase> MaterialFactory::getMegaMaterial(Attributes attributes)
		{
			boost::call_once(initDatabases, databasesFlag);
			Databases* d = databases;
			boost::recursive_mutex::scoped_lock lock(d->mutex);

			Attributes filteredAttributes = {BrickColor::legoGray(), attributes.transparency, attributes.reflectance};

			G3D::ReferenceCountedPointer<RenderBase::MaterialBase> result;
			Database::iterator iter = d->megaDatabase.find(filteredAttributes);
			if (iter != d->megaDatabase.end())
			{
				result = tryLockWeak(iter->second);
			}

			if (result.isNull())
			{
				result = RenderBase::createMaterial();
				// INFERRED: the 2008 body reads the filtered copy (004f1b98 / 004f1bc5 load +0x30 / +0x34, not the arguments).
				if (filteredAttributes.transparency == 1.0f)
				{
					result->appendEmptyLevel();
				}
				else
				{
					result->appendLevel(megaTexture, G3D::Color3::white(), specular, shiny,
					    filteredAttributes.reflectance, filteredAttributes.transparency);
				}
				d->megaDatabase[filteredAttributes] = result;
			}

			return result;
		}

		G3D::ReferenceCountedPointer<RenderBase::MaterialBase> MaterialFactory::getMaterial(Attributes attributes)
		{
			boost::call_once(initDatabases, databasesFlag);
			Databases* d = databases;
			boost::recursive_mutex::scoped_lock lock(d->mutex);

			G3D::ReferenceCountedPointer<RenderBase::MaterialBase> result;
			Database::iterator iter = d->database.find(attributes);
			if (iter != d->database.end())
			{
				result = tryLockWeak(iter->second);
			}

			if (result.isNull())
			{
				G3D::Color3 color3 = attributes.color.color3();
				G3D::ReferenceCountedPointer<TextureProxyBase> texture = getSurfacesTexture(color3);

				result = RenderBase::createMaterial();
				if (attributes.transparency == 1.0f)
				{
					result->appendEmptyLevel();
				}
				else
				{
					result->appendLevel(
					    texture, G3D::Color3::WHITE, specular, shiny, attributes.reflectance, attributes.transparency);
				}
				d->database[attributes] = result;
			}

			return result;
		}
	}

	// INFERRED: the method name; the signature is from the call sites.
	Ogre::MeshPtr AdornRbxGfx::getMesh(std::string name)
	{
		std::map<std::string, Ogre::MeshPtr>::iterator it;
		it = meshes.find(name);
		if (it != meshes.end())
			return it->second;
		return Ogre::MeshPtr();
	}

	GeoPair::GeoPair()
	{
		this->body0 = NULL;
		this->body1 = NULL;
		this->offset0 = NULL;
		this->offset1 = NULL;
	}

	void GeoPair::computeNormalPerpVel(float& normalVel, G3D::Vector3& perpVel, const PairParams& _params)
	{
		G3D::Vector3 body0Velocity = this->body0->getPVUnsafe().linearVelocityAtPoint(_params.position);
		G3D::Vector3 body1Velocity = this->body1->getPVUnsafe().linearVelocityAtPoint(_params.position);
		body1Velocity -= body0Velocity;

		float body1VelDot = _params.normal.dot(body1Velocity);
		normalVel = body1VelDot;
		G3D::Vector3 normalVelMul = _params.normal * body1VelDot;
		perpVel = body1Velocity - normalVelMul;
	}

	void GeoPair::forceToBodies(const G3D::Vector3& _force, const G3D::Vector3& _position)
	{
		this->body0->accumulateForce(-_force, _position);
		this->body1->accumulateForce(_force, _position);
	}

	void GeoPair::computeBallBall(PairParams& _params)
	{
		const PV& body0PV = this->body0->getPVUnsafe();
		const PV& body1PV = this->body1->getPVUnsafe();

		const G3D::Vector3& body0Trans = body0PV.position.translation;
		const G3D::Vector3& body1Trans = body1PV.position.translation;

		_params.normal = body1Trans - body0Trans;
		_params.length = _params.normal.unitize() - this->pairData.radiusSum;
		_params.position = _params.normal * this->pairData.radius0 + body0Trans;
	}

	void GeoPair::computeBallPoint(PairParams& _params)
	{
		const G3D::Vector3& pos0 = this->body0->getPVUnsafe().position.translation;
		const G3D::CoordinateFrame& coord1 = this->body1->getPVUnsafe().position;

		_params.position = coord1.pointToWorldSpace(*this->offset1);
		_params.normal = _params.position - pos0;
		_params.length = _params.normal.unitize() - this->pairData.radius0;
	}

	static G3D::Vector3 somemaththing(const G3D::Vector3& normal, const G3D::Vector3& trans)
	{
		return trans - normal * normal.dot(trans);
	}

	void GeoPair::computeBallEdge(PairParams& _params)
	{
		const G3D::Vector3& pos0 = this->body0->getPVUnsafe().position.translation;
		const G3D::CoordinateFrame& coord1 = this->body1->getPVUnsafe().position;

		G3D::Vector3 edgePoint = coord1.pointToWorldSpace(*this->offset1);
		G3D::Vector3 edge = Math::getWorldNormal(this->pairData.normalID1, coord1);
		G3D::Vector3 delta = edgePoint - pos0;

		_params.normal = delta - edge * delta.dot(edge);
		_params.position = pos0 + _params.normal;
		_params.length = _params.normal.unitize() - this->pairData.radius0;
	}

	void GeoPair::computeBallPlane(PairParams& _params)
	{
		const G3D::Vector3& pos0 = this->body0->getPVUnsafe().position.translation;
		const G3D::CoordinateFrame& coord1 = this->body1->getPVUnsafe().position;
		G3D::Vector3 planePoint = coord1.pointToWorldSpace(*this->offset1);

		_params.normal = -Math::getWorldNormal(this->pairData.normalID1, coord1);

		G3D::Vector3 delta = planePoint - pos0;
		G3D::Vector3 toPlane = _params.normal * delta.dot(_params.normal);

		_params.position = pos0 + toPlane;
		_params.length = toPlane.magnitude() - this->pairData.radius0;
	}

	void GeoPair::computePointPlane(RBX::PairParams& _params)
	{
		_params.position = this->body0->getPVUnsafe().position.pointToWorldSpace(*offset0);
		const G3D::CoordinateFrame& body1PV = this->body1->getPVUnsafe().position;
		G3D::Vector3 body1worldSpace = body1PV.pointToWorldSpace(*offset1);
		_params.normal = -Math::getWorldNormal(this->pairData.normalID1, body1PV);
		_params.length = _params.normal.dot(body1worldSpace - _params.position);
	}

	// is this actually an inline?
	__forceinline float unkClampInline(float d, float max)
	{
		if (fabs(d) > max)
			return max * Math::sign(d);

		return d;
	}

	void GeoPair::computeEdgeEdgePlane(RBX::PairParams& _params)
	{
		const G3D::CoordinateFrame& body0PV = this->body0->getPVUnsafe().position;
		const G3D::CoordinateFrame& body1PV = this->body1->getPVUnsafe().position;

		//world space defines
		G3D::Vector3 body0worldSpace = body0PV.pointToWorldSpace(*this->offset0);
		G3D::Vector3 body1worldSpace = body1PV.pointToWorldSpace(*this->offset1);
		//normals
		G3D::Vector3 body0Normal = Math::getWorldNormal(this->pairData.normalID0, body0PV);
		G3D::Vector3 body1Normal = Math::getWorldNormal(this->pairData.normalID1, body1PV);
		//calcs
		G3D::Vector3 bodyWorldSpaceDelta = body1worldSpace - body0worldSpace;
		float bodyNormalDot = body0Normal.dot(body1Normal);
		float compareResult = 1.0f - bodyNormalDot * bodyNormalDot;
		_params.normal = -Math::getWorldNormal(this->pairData.planeID, body1PV.rotation);
		if (compareResult > 0.00001)
		{
			float body1Dot = -bodyWorldSpaceDelta.dot(body1Normal);
			float body0Dot = bodyWorldSpaceDelta.dot(body0Normal);
			float theSinner = (body0Dot + (bodyNormalDot * body1Dot)) / compareResult;
			theSinner = unkClampInline(theSinner, 6.0f);
			_params.position = body0Normal * theSinner + body0worldSpace;
			_params.length = _params.normal.dot(body1worldSpace - _params.position);
		}
		else
		{
			_params.position = body0worldSpace;
			_params.length = 0.0;
		}
	}

	void GeoPair::computeEdgeEdge(RBX::PairParams& _params)
	{
		const G3D::CoordinateFrame& body0coord = this->body0->getPVUnsafe().position;
		const G3D::CoordinateFrame& body1coord = this->body1->getPVUnsafe().position;

		//world space defines
		G3D::Vector3 body0worldSpace = body0coord.pointToWorldSpace(*this->offset0);
		G3D::Vector3 body1worldSpace = body1coord.pointToWorldSpace(*this->offset1);
		//normals
		G3D::Vector3 body0Normal = Math::getWorldNormal(this->pairData.normalID0, body0coord);
		G3D::Vector3 body1Normal = Math::getWorldNormal(this->pairData.normalID1, body1coord);
		//calcs
		G3D::Vector3 bodyWorldSpaceDelta = body1worldSpace - body0worldSpace;
		float bodyNormalDot = body0Normal.dot(body1Normal);
		float body0Dot = bodyWorldSpaceDelta.dot(body0Normal);
		float body1Dot = -bodyWorldSpaceDelta.dot(body1Normal);
		float compareResult = 1.0f - bodyNormalDot * bodyNormalDot;
		if (compareResult > 0.000001f)
		{
			float bodyDotCalc1 = (body0Dot + body1Dot * bodyNormalDot) * (1.0f / compareResult);
			float bodyDotCalc2 = (body1Dot + body0Dot * bodyNormalDot) * (1.0f / compareResult);
			const G3D::Vector3 body0NormalDotCalc = body0worldSpace + (body0Normal * bodyDotCalc1);
			const G3D::Vector3 body1NormalDotCalc = body1worldSpace + (body1Normal * bodyDotCalc2);
			_params.position = (body1NormalDotCalc + body0NormalDotCalc) * 0.5f;
			_params.normal = body0NormalDotCalc - body1NormalDotCalc;
			_params.length = -_params.normal.unitize();
		}
		else
		{
			_params.position = body0worldSpace;
			_params.normal = body0Normal;
			_params.length = 0.0f;
		}
	}
}
