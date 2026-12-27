// AdornRbxGfxQuad.cpp
// Draws an adornment quad, with a local copy of the Ogre Vector3 class.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast
#include <OgreQuaternion.h>
#define __Vector3_H__ // local copy of the declaration this body was proved against (the shared header differs)
#include "OgreRbx/VRbxFont2008.h"

namespace Ogre
{
	class __declspec(dllimport) Vector3
	{
	public:
		Real x, y, z;

	public:
		inline Vector3() {}

		inline Vector3(const Real fX, const Real fY, const Real fZ) : x(fX), y(fY), z(fZ) {}

		inline explicit Vector3(const Real afCoordinate[3]) : x(afCoordinate[0]), y(afCoordinate[1]), z(afCoordinate[2])
		{
		}

		// Builds a vector from three integers.
		inline explicit Vector3(const int afCoordinate[3])
		{
			x = (Real)afCoordinate[0];
			y = (Real)afCoordinate[1];
			z = (Real)afCoordinate[2];
		}

		inline explicit Vector3(Real* const r) : x(r[0]), y(r[1]), z(r[2]) {}

		inline explicit Vector3(const Real scaler) : x(scaler), y(scaler), z(scaler) {}

		__declspec(noinline) Vector3(const Vector3& rkVector) : x(rkVector.x), y(rkVector.y), z(rkVector.z) {}

		inline Real operator[](const size_t i) const
		{
			((void)0);
			return *(&x + i);
		}

		inline Real& operator[](const size_t i)
		{
			((void)0);
			return *(&x + i);
		}

		inline Real* ptr() { return &x; }

		inline const Real* ptr() const { return &x; }

		// Copies another vector.
		inline Vector3& operator=(const Vector3& rkVector)
		{
			x = rkVector.x;
			y = rkVector.y;
			z = rkVector.z;
			return *this;
		}

		// Sets all components to one value.
		inline Vector3& operator=(const Real fScaler)
		{
			x = fScaler;
			y = fScaler;
			z = fScaler;
			return *this;
		}

		inline bool operator==(const Vector3& rkVector) const
		{
			return (x == rkVector.x && y == rkVector.y && z == rkVector.z);
		}

		inline bool operator!=(const Vector3& rkVector) const
		{
			return (x != rkVector.x || y != rkVector.y || z != rkVector.z);
		}

		inline Vector3 operator+(const Vector3& rkVector) const
		{
			return Vector3(x + rkVector.x, y + rkVector.y, z + rkVector.z);
		}

		inline Vector3 operator-(const Vector3& rkVector) const
		{
			return Vector3(x - rkVector.x, y - rkVector.y, z - rkVector.z);
		}

		inline Vector3 operator*(const Real fScalar) const { return Vector3(x * fScalar, y * fScalar, z * fScalar); }

		inline Vector3 operator*(const Vector3& rhs) const { return Vector3(x * rhs.x, y * rhs.y, z * rhs.z); }

		// Divides by a scalar.
		inline Vector3 operator/(const Real fScalar) const
		{
			((void)0);
			Real fInv = 1.0 / fScalar;
			return Vector3(x * fInv, y * fInv, z * fInv);
		}

		inline Vector3 operator/(const Vector3& rhs) const { return Vector3(x / rhs.x, y / rhs.y, z / rhs.z); }

		inline const Vector3& operator+() const { return *this; }

		inline Vector3 operator-() const { return Vector3(-x, -y, -z); }

		inline friend Vector3 operator*(const Real fScalar, const Vector3& rkVector)
		{
			return Vector3(fScalar * rkVector.x, fScalar * rkVector.y, fScalar * rkVector.z);
		}

		inline friend Vector3 operator/(const Real fScalar, const Vector3& rkVector)
		{
			return Vector3(fScalar / rkVector.x, fScalar / rkVector.y, fScalar / rkVector.z);
		}

		inline friend Vector3 operator+(const Vector3& lhs, const Real rhs)
		{
			return Vector3(lhs.x + rhs, lhs.y + rhs, lhs.z + rhs);
		}

		inline friend Vector3 operator+(const Real lhs, const Vector3& rhs)
		{
			return Vector3(lhs + rhs.x, lhs + rhs.y, lhs + rhs.z);
		}

		inline friend Vector3 operator-(const Vector3& lhs, const Real rhs)
		{
			return Vector3(lhs.x - rhs, lhs.y - rhs, lhs.z - rhs);
		}

		inline friend Vector3 operator-(const Real lhs, const Vector3& rhs)
		{
			return Vector3(lhs - rhs.x, lhs - rhs.y, lhs - rhs.z);
		}

		// Adds a vector in place.
		inline Vector3& operator+=(const Vector3& rkVector)
		{
			x += rkVector.x;
			y += rkVector.y;
			z += rkVector.z;
			return *this;
		}

		// Adds a scalar to each component.
		inline Vector3& operator+=(const Real fScalar)
		{
			x += fScalar;
			y += fScalar;
			z += fScalar;
			return *this;
		}

		// Subtracts a vector in place.
		inline Vector3& operator-=(const Vector3& rkVector)
		{
			x -= rkVector.x;
			y -= rkVector.y;
			z -= rkVector.z;
			return *this;
		}

		// Subtracts a scalar from each component.
		inline Vector3& operator-=(const Real fScalar)
		{
			x -= fScalar;
			y -= fScalar;
			z -= fScalar;
			return *this;
		}

		// Scales in place.
		inline Vector3& operator*=(const Real fScalar)
		{
			x *= fScalar;
			y *= fScalar;
			z *= fScalar;
			return *this;
		}

		// Multiplies componentwise in place.
		inline Vector3& operator*=(const Vector3& rkVector)
		{
			x *= rkVector.x;
			y *= rkVector.y;
			z *= rkVector.z;
			return *this;
		}

		// Divides by a scalar in place.
		inline Vector3& operator/=(const Real fScalar)
		{
			((void)0);
			Real fInv = 1.0 / fScalar;
			x *= fInv;
			y *= fInv;
			z *= fInv;
			return *this;
		}

		// Divides componentwise in place.
		inline Vector3& operator/=(const Vector3& rkVector)
		{
			x /= rkVector.x;
			y /= rkVector.y;
			z /= rkVector.z;
			return *this;
		}

		inline Real length() const { return Math::Sqrt(x * x + y * y + z * z); }

		inline Real squaredLength() const { return x * x + y * y + z * z; }

		inline Real distance(const Vector3& rhs) const { return (*this - rhs).length(); }

		inline Real squaredDistance(const Vector3& rhs) const { return (*this - rhs).squaredLength(); }

		inline Real dotProduct(const Vector3& vec) const { return x * vec.x + y * vec.y + z * vec.z; }

		inline Real absDotProduct(const Vector3& vec) const
		{
			return Math::Abs(x * vec.x) + Math::Abs(y * vec.y) + Math::Abs(z * vec.z);
		}

		// Scales to unit length and returns the old length.
		inline Real normalise()
		{
			Real fLength = Math::Sqrt(x * x + y * y + z * z);
			if (fLength > 1e-08)
			{
				Real fInvLength = 1.0 / fLength;
				x *= fInvLength;
				y *= fInvLength;
				z *= fInvLength;
			}
			return fLength;
		}

		inline Vector3 crossProduct(const Vector3& rkVector) const
		{
			return Vector3(
			    y * rkVector.z - z * rkVector.y, z * rkVector.x - x * rkVector.z, x * rkVector.y - y * rkVector.x);
		}

		inline Vector3 midPoint(const Vector3& vec) const
		{
			return Vector3((x + vec.x) * 0.5, (y + vec.y) * 0.5, (z + vec.z) * 0.5);
		}

		// True if every component is smaller.
		inline bool operator<(const Vector3& rhs) const
		{
			if (x < rhs.x && y < rhs.y && z < rhs.z)
				return true;
			return false;
		}

		// True if every component is larger.
		inline bool operator>(const Vector3& rhs) const
		{
			if (x > rhs.x && y > rhs.y && z > rhs.z)
				return true;
			return false;
		}

		// Keeps the componentwise minimum.
		inline void makeFloor(const Vector3& cmp)
		{
			if (cmp.x < x)
				x = cmp.x;
			if (cmp.y < y)
				y = cmp.y;
			if (cmp.z < z)
				z = cmp.z;
		}

		// Keeps the componentwise maximum.
		inline void makeCeil(const Vector3& cmp)
		{
			if (cmp.x > x)
				x = cmp.x;
			if (cmp.y > y)
				y = cmp.y;
			if (cmp.z > z)
				z = cmp.z;
		}

		// Returns a unit vector at right angles to this one.
		inline Vector3 perpendicular(void) const
		{
			static const Real fSquareZero = 1e-06 * 1e-06;
			Vector3 perp = this->crossProduct(Vector3::UNIT_X);
			if (perp.squaredLength() < fSquareZero)
			{
				perp = this->crossProduct(Vector3::UNIT_Y);
			}
			perp.normalise();
			return perp;
		}

		// Returns this direction tilted by an angle at a random rotation.
		inline Vector3 randomDeviant(const Radian& angle, const Vector3& up = Vector3::ZERO) const
		{
			Vector3 newUp;
			if (up == Vector3::ZERO)
			{
				newUp = this->perpendicular();
			}
			else
			{
				newUp = up;
			}
			Quaternion q;
			q.FromAngleAxis(Radian(Math::UnitRandom() * Math::TWO_PI), *this);
			newUp = q * newUp;
			q.FromAngleAxis(angle, newUp);
			return q * (*this);
		}

		// Returns the shortest rotation from this direction to another.
		Quaternion getRotationTo(const Vector3& dest, const Vector3& fallbackAxis = Vector3::ZERO) const
		{
			Quaternion q;
			Vector3 v0 = *this;
			Vector3 v1 = dest;
			v0.normalise();
			v1.normalise();
			Real d = v0.dotProduct(v1);
			if (d >= 1.0f)
			{
				return Quaternion::IDENTITY;
			}
			if (d < (1e-6f - 1.0f))
			{
				if (fallbackAxis != Vector3::ZERO)
				{
					q.FromAngleAxis(Radian(Math::PI), fallbackAxis);
				}
				else
				{
					Vector3 axis = Vector3::UNIT_X.crossProduct(*this);
					if (axis.isZeroLength())
						axis = Vector3::UNIT_Y.crossProduct(*this);
					axis.normalise();
					q.FromAngleAxis(Radian(Math::PI), axis);
				}
			}
			else
			{
				Real s = Math::Sqrt((1 + d) * 2);
				Real invs = 1 / s;
				Vector3 c = v0.crossProduct(v1);
				q.x = c.x * invs;
				q.y = c.y * invs;
				q.z = c.z * invs;
				q.w = s * 0.5;
				q.normalise();
			}
			return q;
		}

		inline bool isZeroLength(void) const
		{
			Real sqlen = (x * x) + (y * y) + (z * z);
			return (sqlen < (1e-06 * 1e-06));
		}

		// Returns a unit-length copy.
		inline Vector3 normalisedCopy(void) const
		{
			Vector3 ret = *this;
			ret.normalise();
			return ret;
		}

		inline Vector3 reflect(const Vector3& normal) const
		{
			return Vector3(*this - (2 * this->dotProduct(normal) * normal));
		}

		inline bool positionEquals(const Vector3& rhs, Real tolerance = 1e-03) const
		{
			return Math::RealEqual(x, rhs.x, tolerance) && Math::RealEqual(y, rhs.y, tolerance) &&
			       Math::RealEqual(z, rhs.z, tolerance);
		}

		inline bool positionCloses(const Vector3& rhs, Real tolerance = 1e-03f) const
		{
			return squaredDistance(rhs) <= (squaredLength() + rhs.squaredLength()) * tolerance;
		}

		// True if two directions differ by no more than a tolerance.
		inline bool directionEquals(const Vector3& rhs, const Radian& tolerance) const
		{
			Real dot = dotProduct(rhs);
			Radian angle = Math::ACos(dot);
			return Math::Abs(angle.valueRadians()) <= tolerance.valueRadians();
		}

		static const Vector3 ZERO;
		static const Vector3 UNIT_X;
		static const Vector3 UNIT_Y;
		static const Vector3 UNIT_Z;
		static const Vector3 NEGATIVE_UNIT_Z;
		static const Vector3 UNIT_SCALE;

		inline __declspec(dllimport) friend std::ostream& operator<<(std::ostream& o, const Vector3& v)
		{
			o << "Vector3(" << v.x << ", " << v.y << ", " << v.z << ")";
			return o;
		}
	};
}

#define __Sphere_H_ // local copy of the declaration this body was proved against (the shared header differs)

namespace Ogre
{
	class __declspec(dllimport) Sphere
	{
	protected:
		Real mRadius;
		Vector3 mCenter;

	public:
		Sphere() : mRadius(1.0), mCenter(Vector3::ZERO) {}

		__forceinline Sphere(const Vector3& center, Real radius) : mRadius(radius), mCenter(center) {}

		__forceinline Sphere(const Vector3& center, Real radius, int) : mRadius(radius) { mCenter = center; }

		Real getRadius(void) const { return mRadius; }

		void setRadius(Real radius) { mRadius = radius; }

		const Vector3& getCenter(void) const { return mCenter; }

		void setCenter(const Vector3& center) { mCenter = center; }

		bool intersects(const Sphere& s) const
		{
			return (s.mCenter - mCenter).squaredLength() <= Math::Sqr(s.mRadius + mRadius);
		}

		bool intersects(const AxisAlignedBox& box) const { return Math::intersects(*this, box); }

		bool intersects(const Plane& plane) const { return Math::intersects(*this, plane); }

		bool intersects(const Vector3& v) const { return ((v - mCenter).squaredLength() <= Math::Sqr(mRadius)); }
	};
}

#include "RbxGraphics/Adorn2008.h"
#include <OgreSceneManager.h>
#include <OgreManualObject.h>
#include "OgreRbx/RbxEntity2008.h"

namespace Ogre
{
	class RbxSceneNode : public SceneNode
	{
		typedef std::map<unsigned long, Matrix4*> TransformMap;
		mutable TransformMap transforms;

	public:
		RbxSceneNode(SceneManager*, const String&);
		virtual ~RbxSceneNode();
		virtual void setTransform(unsigned long, const Matrix4&);
		virtual const Matrix4& getTransform(unsigned long) const;
		virtual bool hasTransform(unsigned long) const;
		virtual void setSphere(unsigned long, const Sphere&);
		virtual const Sphere& getSphere(unsigned long) const;
	};

	SharedPtr<RbxFont> loadRbxFont(const std::string&);
}

namespace RBX
{
	class AdornContextView
	{
	public:
		int unknown0;
		Ogre::SceneManager* mSceneManager;
		Ogre::Camera* mCamera;

		Ogre::SceneManager* sceneManager() { return mSceneManager; }

		Ogre::Camera* camera() { return mCamera; }

		void* renderContext() { return (char*)this + 0x18; }
	};

	std::string nativeResolveFile(const char*);

	class AdornRbxGfx : public Adorn
	{
	public:
		AdornContextView* engine;
		std::string label;
		Ogre::MaterialPtr textureMaterial;
		Ogre::SceneNode* root;
		Ogre::RbxSceneNode* renderNode;
		Ogre::MaterialPtr solidMaterial;
		int particleCount;
		std::vector<Ogre::RbxSubEntity*> freeSubEntities;
		std::vector<Ogre::RbxSubEntity*> activeSubEntities;
		typedef std::map<std::string, Ogre::MeshPtr> MeshCache;
		MeshCache meshes;
		Ogre::RbxEntity* entity;
		Ogre::SceneNode* explosionRoot;
		std::vector<Ogre::SceneNode*> explosionNodes;
		typedef std::map<std::string, Ogre::SceneNode*> NodeCache;
		NodeCache explosions;
		Ogre::SceneNode* sparkleRoot;
		std::vector<Ogre::SceneNode*> sparkleNodes;
		NodeCache sparkles;
		G3D::CoordinateFrame coordinateFrame;
		AdornRbxGfx(AdornContextView*);
		virtual ~AdornRbxGfx();
		virtual G3D::ReferenceCountedPointer<TextureProxyBase> createTextureProxy(const std::string& filename);
		virtual void prepareRenderPass();
		virtual void finishRenderPass();
		virtual G3D::Rect2D getViewport() const;
		virtual int getWidth() const;
		virtual int getHeight() const;
		virtual void setTexture(int id, G3D::ReferenceCountedPointer<TextureProxyBase> _texture);
		virtual G3D::Rect2D getTextureSize(G3D::ReferenceCountedPointer<TextureProxyBase> _texture) const;
		virtual void line2d(const G3D::Vector2& p0, const G3D::Vector2& p1, const G3D::Color4& color) const;
		virtual void outlineRect2d(const G3D::Rect2D& rect, float thick, const G3D::Color4& color) const;
		virtual void rect2d(const G3D::Rect2D& rect, const G3D::Color4& color) const;
		virtual G3D::Vector2 get2DStringBounds(const std::string& s, double size, Spacing spacing) const;
		virtual G3D::Vector2 drawFont2D(const std::string& s, const G3D::Vector2& pos2d, double size,
		    const G3D::Color4& color, const G3D::Color4& outline, XAlign xalign, YAlign yalign, Spacing spacing) const;
		virtual void setObjectToWorldMatrix(const G3D::CoordinateFrame& c);
		virtual void setColor(const G3D::Color4& color);
		virtual void box(const G3D::AABox& box, const G3D::Color4& solidColor, const G3D::Color4& wireColor);
		virtual void sphere(const G3D::Sphere& sphere, const G3D::Color4& solidColor, const G3D::Color4& wireColor);
		virtual void explosion(const G3D::Sphere& sph, const G3D::Color4& solidColor, const G3D::Color4& wireColor);
		virtual void sparkle();
		virtual void cylinderAlongX(
		    float radius, float length, const G3D::Color4& solidColor, const G3D::Color4& wireColor);
		virtual void ray(const G3D::Ray& ray, const G3D::Color4& color, float scale);
		virtual void lineSegment(const G3D::LineSegment& lineSegment, const G3D::Color4& color, float scale);
		virtual void axes(const G3D::Color4& xColor, const G3D::Color4& yColor, const G3D::Color4& zColor, float scale);
		virtual void quad(const G3D::Vector3& v0, const G3D::Vector3& v1, const G3D::Vector3& v2,
		    const G3D::Vector3& v3, const G3D::Color4& color);
		Ogre::SceneManager* sceneManager() { return engine->sceneManager(); }

	private:
		std::string uniqueName();
		void setColorMaterial(const G3D::Color4&, int);
		void getObjectToWorld(Ogre::Matrix4&);
		void addMesh(const Ogre::MeshPtr&, const Ogre::Matrix4&, const Ogre::MaterialPtr&);
	};

	static Ogre::MeshPtr adornQuadMesh;
	extern std::string adornMeshSuffix;

	// Draws a quad, skipping it when off screen or too far away.
	void AdornRbxGfx::quad(const G3D::Vector3& v0, const G3D::Vector3& v1, const G3D::Vector3& v2,
	    const G3D::Vector3& v3, const G3D::Color4& color)
	{
		float y = v0.y - v2.y;
		float z = v0.z - v2.z;
		if (y < 0)
			y = -y;
		if (z < 0)
			z = -z;
		float extent = y > z ? y : z;
		Ogre::Vector3 center(v0.x, (v1.y + v3.y + v2.y + v0.y) * 0.25f, (v1.z + v3.z + v0.z + v2.z) * 0.25f);
		const G3D::Vector3& position = coordinateFrame.translation;
		Ogre::Sphere bounds(
		    Ogre::Vector3(position.x + center.x, position.y + center.y, position.z + center.z), extent * 1.4f);
		const Ogre::Vector3& eye = engine->camera()->getDerivedPosition();
		Ogre::Vector3 delta(position.x - eye.x, position.y - eye.y, position.z - eye.z);
		if (!engine->camera()->isVisible(bounds, 0))
			return;
		if (delta.squaredLength() > extent * extent * 3600.0f)
			return;
		setColorMaterial(color, 0);
		if (!(v0.x == v1.x && v1.x == v2.x && v2.x == v3.x))
			throw std::runtime_error("Bad: quad not handled");
		if (adornQuadMesh.isNull())
		{
			Ogre::ManualObject* object = sceneManager()->createManualObject("ln" + uniqueName());
			object->begin("", Ogre::RenderOperation::OT_TRIANGLE_LIST);
			object->position(0, 0.5f, 0.5f);
			object->normal(Ogre::Vector3(1, 0, 0));
			object->index(0);
			object->position(0, -0.5f, 0.5f);
			object->normal(Ogre::Vector3(1, 0, 0));
			object->index(1);
			object->position(0, -0.5f, -0.5f);
			object->normal(Ogre::Vector3(1, 0, 0));
			object->index(2);
			object->position(0, 0.5f, 0.5f);
			object->normal(Ogre::Vector3(1, 0, 0));
			object->index(3);
			object->position(0, -0.5f, -0.5f);
			object->normal(Ogre::Vector3(1, 0, 0));
			object->index(4);
			object->position(0, 0.5f, -0.5f);
			object->normal(Ogre::Vector3(1, 0, 0));
			object->index(5);
			object->end();
			adornQuadMesh = object->convertToMesh(
			    sceneManager()->getName() + adornMeshSuffix, Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME);
			Ogre::Mesh* mesh = adornQuadMesh.getPointer();
			float radius = mesh->getBoundingSphereRadius();
			Ogre::Sphere parameter(mesh->getBounds().getCenter(), radius, 0);
			renderNode->setSphere(reinterpret_cast<unsigned long>(adornQuadMesh->getSubMesh(0)), parameter);
		}
		Ogre::Matrix4 world;
		getObjectToWorld(world);
		Ogre::Matrix4 local;
		local.makeTransform(center, Ogre::Vector3(1, v2.y - v0.y, v2.z - v0.z), Ogre::Quaternion(1, 0, 0, 0));
		world = world * local;
		addMesh(adornQuadMesh, world, textureMaterial);
	}

	std::string adornMeshSuffix("q0adorn");
}
