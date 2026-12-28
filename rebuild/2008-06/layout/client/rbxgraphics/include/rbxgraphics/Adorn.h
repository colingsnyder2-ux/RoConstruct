// Adorn.h
// Declares Adorn, Spacing, XAlign, YAlign.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include <string>
#include <G3D/Vector2.h>
#include <G3D/Vector3.h>
#include <G3D/Rect2D.h>
#include <G3D/Color4.h>
#include <G3D/CoordinateFrame.h>
#include <G3D/AABox.h>
#include <G3D/Sphere.h>
#include <G3D/Ray.h>
#include <G3D/LineSegment.h>
#include "RbxGraphics/TextureProxyBase.h"

namespace RBX
{
	class __declspec(novtable) Adorn
	{
	public:
		enum Spacing
		{
			PROPORTIONAL_SPACING,
			FIXED_SPACING
		};
		enum XAlign
		{
			XALIGN_RIGHT,
			XALIGN_LEFT,
			XALIGN_CENTER
		};
		enum YAlign
		{
			YALIGN_TOP,
			YALIGN_BASELINE,
			YALIGN_CENTER,
			YALIGN_BOTTOM
		};

	public:
		Adorn()
		{
		}
		virtual ~Adorn()                                                                    // slot 0  (+0x00)
		{
		}
	public:
		virtual TextureProxyBaseRef createTextureProxy(const std::string& filename) = 0;     // slot 1  (+0x04)
		virtual void prepareRenderPass() {}                                                  // slot 2  (+0x08)
		virtual void finishRenderPass() {}                                                   // slot 3  (+0x0c)
		virtual G3D::Rect2D getViewport() const = 0;                                         // slot 4  (+0x10)
		virtual int getWidth() const = 0;                                                    // slot 5  (+0x14)
		virtual int getHeight() const = 0;                                                   // slot 6  (+0x18)
		virtual void setTexture(int id, TextureProxyBaseRef _texture) = 0;                   // slot 7  (+0x1c)
		virtual G3D::Rect2D getTextureSize(TextureProxyBaseRef _texture) const = 0;          // slot 8  (+0x20)
		virtual void line2d(const G3D::Vector2& p0, const G3D::Vector2& p1, const G3D::Color4& color) const = 0;   // 9
		virtual void outlineRect2d(const G3D::Rect2D& rect, float thick, const G3D::Color4& color) const = 0;      // 10
		virtual void rect2d(const G3D::Rect2D& rect, const G3D::Color4& color) const = 0;                          // 11
		virtual G3D::Vector2 get2DStringBounds(const std::string& s, double size, Spacing spacing) const = 0;      // 12
		virtual G3D::Vector2 drawFont2D(const std::string& s, const G3D::Vector2& pos2d, double size,
		                                const G3D::Color4& color, const G3D::Color4& outline, XAlign xalign,
		                                YAlign yalign, Spacing spacing) const = 0;                                 // 13
		virtual void setObjectToWorldMatrix(const G3D::CoordinateFrame& c) = 0;              // slot 14 (+0x38)
		virtual void setColor(const G3D::Color4& color) = 0;                                 // slot 15 (+0x3c)
		virtual void box(const G3D::AABox& box, const G3D::Color4& solidColor, const G3D::Color4& wireColor) = 0;   // 16
		virtual void sphere(const G3D::Sphere& sphere, const G3D::Color4& solidColor,
		                    const G3D::Color4& wireColor) = 0;                               // slot 17 (+0x44)
		virtual void explosion(const G3D::Sphere& sph, const G3D::Color4& solidColor,
		                       const G3D::Color4& wireColor) = 0;                            // slot 18 (+0x48)
		virtual void sparkle() {}                                                            // slot 19 (+0x4c)
		virtual void cylinderAlongX(float radius, float length, const G3D::Color4& solidColor,
		                            const G3D::Color4& wireColor) = 0;                       // slot 20 (+0x50)
		virtual void ray(const G3D::Ray& ray, const G3D::Color4& color, float scale) = 0;    // slot 21 (+0x54)
		virtual void lineSegment(const G3D::LineSegment& lineSegment, const G3D::Color4& color, float scale) = 0;  // 22
		virtual void axes(const G3D::Color4& xColor, const G3D::Color4& yColor, const G3D::Color4& zColor,
		                  float scale) = 0;                                                  // slot 23 (+0x5c)
		virtual void quad(const G3D::Vector3& v0, const G3D::Vector3& v1, const G3D::Vector3& v2,
		                  const G3D::Vector3& v3, const G3D::Color4& color) = 0;             // slot 24 (+0x60)
	};
}
