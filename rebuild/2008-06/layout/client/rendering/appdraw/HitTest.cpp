// HitTest.cpp
// Ray hit tests for box, ball and cylinder parts and drag handles.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <AppDraw/HitTest.h>
#include "G3D/CollisionDetection.h"
#include "G3D/AABox.h"
#include "G3D/Capsule.h"
#include "G3D/Sphere.h"

namespace RBX
{
	// Returns a handle radius that grows with distance so it stays clickable.
	float HitTest::distanceToHandleRadius(const G3D::Vector3& origin, const G3D::Vector3& point)
	{
		float distance = (origin - point).magnitude();
		float radius = 0.5f;
		if (distance > 0.5f / (3.14f / 180.0f))
			radius = distance * (3.14f / 180.0f);
		return radius;
	}

	// Tests a ray against a box part.
	bool HitTest::hitTestBox(
	    const Part& part, G3D::Ray& rayInPartCoords, G3D::Vector3& hitPointInPartCoords, float gridToReal)
	{
		G3D::Vector3 halfRealSize = part.gridSize * gridToReal * 0.5;
		return G3D::CollisionDetection::collisionLocationForMovingPointFixedAABox(rayInPartCoords.origin,
		    rayInPartCoords.direction, G3D::AABox(-halfRealSize, halfRealSize), hitPointInPartCoords);
	}

	// Tests a ray against a ball part.
	bool HitTest::hitTestBall(
	    const Part& part, G3D::Ray& rayInPartCoords, G3D::Vector3& hitPointInPartCoords, float gridToReal)
	{
		float radius = part.gridSize.x * gridToReal * 0.5;
		return G3D::CollisionDetection::collisionTimeForMovingPointFixedSphere(rayInPartCoords.origin,
		           rayInPartCoords.direction, G3D::Sphere(G3D::Vector3::ZERO3, radius),
		           hitPointInPartCoords) != G3D::inf();
	}

	// Tests a ray against a cylinder part.
	bool HitTest::hitTestCylinder(
	    const Part& part, G3D::Ray& rayInPartCoords, G3D::Vector3& hitPointInPartCoords, float gridToReal)
	{
		float radius = part.gridSize.z * gridToReal * 0.5;
		G3D::Vector3 p0(part.gridSize.x * gridToReal * 0.5, 0, 0);
		return G3D::CollisionDetection::collisionTimeForMovingPointFixedCapsule(rayInPartCoords.origin,
		           rayInPartCoords.direction, G3D::Capsule(G3D::Vector3::ZERO3, p0, radius),
		           hitPointInPartCoords) != G3D::inf();
	}

	// Runs the hit test matching the part's shape.
	bool HitTest::hitTest(
	    const Part& part, G3D::Ray& rayInPartCoords, G3D::Vector3& hitPointInPartCoords, float gridToReal)
	{
		switch (part.type)
		{
		case Part::BALL_PART:
			return hitTestBall(part, rayInPartCoords, hitPointInPartCoords, gridToReal);

		case Part::BLOCK_PART:
			return hitTestBox(part, rayInPartCoords, hitPointInPartCoords, gridToReal);

		case Part::CYLINDER_PART:
			return hitTestCylinder(part, rayInPartCoords, hitPointInPartCoords, gridToReal);
		}

		return false;
	}
}

#include "AppDraw/Textures.h"

namespace RBX
{
	extern ContentProvider* guiContentProvider;

	// Returns a texture proxy for a content id, or null if loading fails.
	TextureProxyBaseRef Textures::getTextureProxy(Adorn* adorn, const ContentId& id)
	{
		try
		{
			std::string fileName = guiContentProvider->getFile(id);
			return adorn->createTextureProxy(fileName);
		}
		catch (std::exception&)
		{
			return NULL;
		}
	}
}

#include "AppDraw/Fonts.h"
#include "ContentPaths.h"

namespace RBX
{
	G3D::GFontRef Fonts::fontRef;

	// Loads the Comics font on first use and returns it, ignoring load errors.
	G3D::GFontRef Fonts::getFont()
	{
		if (fontRef.isNull())
		{
			try
			{
				fontRef = G3D::GFont::fromFile(LDraw2Lua::resolveMapPath("Fonts\\comics.fnt"));
			}
			catch (std::exception&)
			{
			}
		}

		return fontRef;
	}
}
