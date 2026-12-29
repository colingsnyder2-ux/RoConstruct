// AdornG3D.cpp
// G3D implementation of the 2D and 3D drawing interface, plus raw shape drawing helpers.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "AppDraw/AdornG3D.h"
#include "G3D/AABox.h"
#include "G3D/Vector2.h"
#include "G3D/Color4.h"
#include "GLG3D/RenderDevice.h"
#include "util/Rect.h"

namespace RBX
{
    class DrawPrimitives
    {
    public:
        static void rawBox(const G3D::AABox& box, G3D::RenderDevice* rd);
        static void rawSphere(float radius, G3D::RenderDevice* rd);
        static void rawCylinderAlongX(float radius, float axis, G3D::RenderDevice* rd);
        static void rect2d(const Rect& rect, G3D::RenderDevice* rd, const G3D::Color4& color);
        static void line2d(const G3D::Vector2& p0, const G3D::Vector2& p1, G3D::RenderDevice* rd, const G3D::Color4& color);
        static void outlineRect2d(const Rect& rect, float thick, G3D::RenderDevice* rd, const G3D::Color4& color);
    };
}
#include "AppDraw/Textures.h"
#include "GLG3D/Draw.h"
#include "RenderLib/TextureProxy.h"
#include "util/IndexBox.h"

namespace RBX
{
	G3D::Rect2D AdornG3D::getViewport() const
	{
		return renderDevice->getViewport();
	}

	int AdornG3D::getWidth() const
	{
		return renderDevice->getWidth();
	}

	int AdornG3D::getHeight() const
	{
		return renderDevice->getHeight();
	}

	// Returns a texture's bounds, or an empty rect.
	G3D::Rect2D AdornG3D::getTextureSize(TextureProxyBaseRef _texture) const
	{
		if (_texture.notNull())
		{
			G3D::TextureRef texture = _texture->resolve(renderDevice);

			if (texture.notNull())
				return texture->rect2DBounds();
		}

		return G3D::Rect2D();
	}

	// Binds a texture to a unit, or unbinds it.
	void AdornG3D::setTexture(int id, TextureProxyBaseRef _texture)
	{
		if (_texture.notNull())
		{
			renderDevice->setTexture(id, _texture->resolve(renderDevice));
		}
		else
		{
			renderDevice->setTexture(id, NULL);
		}
	}

	void AdornG3D::rect2d(const G3D::Rect2D& rect, const G3D::Color4& color) const
	{
		DrawPrimitives::rect2d(Rect(rect), renderDevice, color);
	}

	void AdornG3D::outlineRect2d(const G3D::Rect2D& rect, float thick, const G3D::Color4& color) const
	{
		DrawPrimitives::outlineRect2d(Rect(rect), thick, renderDevice, color);
	}

	void AdornG3D::line2d(const G3D::Vector2& p0, const G3D::Vector2& p1, const G3D::Color4& color) const
	{
		DrawPrimitives::line2d(p0, p1, renderDevice, color);
	}

	G3D::Vector2 AdornG3D::get2DStringBounds(const std::string& s, double size, Adorn::Spacing spacing) const
	{
		G3D::GFontRef font = Fonts::getFont();
		return font->get2DStringBounds(s, size, static_cast<G3D::GFont::Spacing>(spacing));
	}

	// Draws 2D text with the default font.
	G3D::Vector2 AdornG3D::drawFont2D(const std::string& s, const G3D::Vector2& pos2d, double size,
	    const G3D::Color4& color, const G3D::Color4& outline, Adorn::XAlign xalign, Adorn::YAlign yalign,
	    Adorn::Spacing spacing) const
	{
		G3D::GFontRef font = Fonts::getFont();
		return font->draw2D(renderDevice, s, pos2d, size, color, outline, static_cast<G3D::GFont::XAlign>(xalign),
		    static_cast<G3D::GFont::YAlign>(yalign), static_cast<G3D::GFont::Spacing>(spacing));
	}

	void AdornG3D::setObjectToWorldMatrix(const G3D::CoordinateFrame& c)
	{
		renderDevice->setObjectToWorldMatrix(c);
	}

	void AdornG3D::box(const G3D::AABox& box, const G3D::Color4& solidColor, const G3D::Color4& wireColor)
	{
		setColor(solidColor);
		DrawPrimitives::rawBox(box, renderDevice);
	}

	void AdornG3D::sphere(const G3D::Sphere& sphere, const G3D::Color4& solidColor, const G3D::Color4& wireColor)
	{
		setColor(solidColor);
		DrawPrimitives::rawSphere(sphere.radius, renderDevice);
	}

	void AdornG3D::explosion(const G3D::Sphere& sph, const G3D::Color4& solidColor, const G3D::Color4& wireColor)
	{
		sphere(sph, solidColor, wireColor);
	}

	void AdornG3D::cylinderAlongX(
	    float radius, float length, const G3D::Color4& solidColor, const G3D::Color4& wireColor)
	{
		setColor(solidColor);
		DrawPrimitives::rawCylinderAlongX(radius, length, renderDevice);
	}

	void AdornG3D::ray(const G3D::Ray& ray, const G3D::Color4& color, float scale)
	{
		G3D::Draw::ray(ray, renderDevice, color, scale);
	}

	void AdornG3D::lineSegment(const G3D::LineSegment& lineSegment, const G3D::Color4& color, float scale)
	{
		G3D::Draw::lineSegment(lineSegment, renderDevice, color, scale);
	}

	void AdornG3D::axes(const G3D::Color4& xColor, const G3D::Color4& yColor, const G3D::Color4& zColor, float scale)
	{
		G3D::Draw::axes(renderDevice, xColor, yColor, zColor, scale);
	}

	// Draws a single coloured quad.
	void AdornG3D::quad(const G3D::Vector3& v0, const G3D::Vector3& v1, const G3D::Vector3& v2, const G3D::Vector3& v3,
	    const G3D::Color4& color)
	{
		setColor(color);
		renderDevice->beginPrimitive(G3D::RenderDevice::QUADS);
		renderDevice->sendVertex(v0);
		renderDevice->sendVertex(v1);
		renderDevice->sendVertex(v2);
		renderDevice->sendVertex(v3);
		renderDevice->endPrimitive();
	}

	TextureProxyBaseRef AdornG3D::createTextureProxy(const std::string& filename)
	{
		Render::TextureProxy* proxy = new Render::TextureProxy(textureManager, filename, false);
		return TextureProxyBaseRef(proxy);
	}

	void AdornG3D::setColor(const G3D::Color4& color)
	{
		renderDevice->setColor(color);
	}

	// Draws a filled sphere with GLU.
	__declspec(noinline) void DrawPrimitives::rawSphere(float radius, G3D::RenderDevice* rd)
	{
		glPushMatrix();

		GLUquadric* quadric = gluNewQuadric();
		gluQuadricDrawStyle(quadric, GLU_FILL);
		gluSphere(quadric, radius, 15, 15);
		gluDeleteQuadric(quadric);

		glPopMatrix();
	}

	// Draws a capped cylinder along the X axis with GLU.
	void DrawPrimitives::rawCylinderAlongX(float radius, float length, G3D::RenderDevice* rd)
	{
		GLUquadric* quadric;

		glPushMatrix();

		glRotatef(90.0, 0.0, 1.0, 0.0);
		glTranslatef(0.0, 0.0, -length * 0.5);

		quadric = gluNewQuadric();
		gluQuadricDrawStyle(quadric, GLU_FILL);
		gluCylinder(quadric, radius, radius, length, 12, 1);
		gluDeleteQuadric(quadric);

		glTranslatef(0.0, 0.0, length);

		quadric = gluNewQuadric();
		gluQuadricDrawStyle(quadric, GLU_FILL);
		gluDisk(quadric, 0.0, radius, 12, 1);
		gluDeleteQuadric(quadric);
		glRotatef(180.0, 0.0, 1.0, 0.0);

		glTranslatef(0.0, 0.0, length);

		quadric = gluNewQuadric();
		gluQuadricDrawStyle(quadric, GLU_FILL);
		gluDisk(quadric, 0.0, radius, 12, 1);
		gluDeleteQuadric(quadric);

		glPopMatrix();
	}

	// Draws a solid axis-aligned box with face normals.
	void DrawPrimitives::rawBox(const G3D::AABox& box, G3D::RenderDevice* rd)
	{
		IndexBox indexBox(box.low(), box.high());

		G3D::Vector3 v0, v1, v2, v3;

		rd->beginPrimitive(G3D::RenderDevice::QUADS);

		for (int f = 0; f < 6; ++f)
		{
			indexBox.getFaceCorners(f, v0, v1, v2, v3);

			rd->setNormal(G3D::Vector3(IndexBox::INDEXBOX_FACE_TO_NORMAL[f][0], IndexBox::INDEXBOX_FACE_TO_NORMAL[f][1],
			    IndexBox::INDEXBOX_FACE_TO_NORMAL[f][2]));
			rd->sendVertex(v0);
			rd->sendVertex(v1);
			rd->sendVertex(v2);
			rd->sendVertex(v3);
		}

		rd->endPrimitive();
	}

	// Draws the outline of a 2D rectangle with a given thickness.
	void DrawPrimitives::outlineRect2d(const Rect& rect, float thick, G3D::RenderDevice* rd, const G3D::Color4& color)
	{
		float left = rect.low.x;
		float top = rect.low.y;

		float right = rect.high.x;
		float bottom = rect.high.y;

		rd->setColor(color);
		rd->setLineWidth(thick);
		rd->setNormal(G3D::Vector3(0.0f, 0.0f, 1.0f));

		rd->beginPrimitive(G3D::RenderDevice::LINES);
		rd->sendVertex(G3D::Vector2(left, top));

		rd->sendVertex(G3D::Vector2(right, top));
		rd->sendVertex(G3D::Vector2(right, top));

		rd->sendVertex(G3D::Vector2(right, bottom));
		rd->sendVertex(G3D::Vector2(right, bottom));

		rd->sendVertex(G3D::Vector2(left, bottom));
		rd->sendVertex(G3D::Vector2(left, bottom));

		rd->sendVertex(G3D::Vector2(left, top));
		rd->endPrimitive();
	}

	// Draws a 2D line.
	void DrawPrimitives::line2d(
	    const G3D::Vector2& p0, const G3D::Vector2& p1, G3D::RenderDevice* rd, const G3D::Color4& color)
	{
		rd->setColor(color);
		rd->setLineWidth(1.0);
		rd->beginPrimitive(G3D::RenderDevice::LINES);
		rd->setNormal(G3D::Vector3(0.0f, 0.0f, 1.0f));
		rd->sendVertex(p0);
		rd->sendVertex(p1);
		rd->endPrimitive();
	}

	// Draws a filled 2D rectangle with alpha blending.
	void DrawPrimitives::rect2d(const Rect& rect, G3D::RenderDevice* rd, const G3D::Color4& color)
	{
		rd->setBlendFunc(G3D::RenderDevice::BLEND_SRC_ALPHA, G3D::RenderDevice::BLEND_ONE_MINUS_SRC_ALPHA,
		    G3D::RenderDevice::BLENDEQ_ADD);

		G3D::Draw::rect2D(G3D::Rect2D::xyxy(rect.low, rect.high), rd, color, G3D::Vector2(1.0f, 1.0f),
		    G3D::Vector2(1.0f, 1.0f), G3D::Vector2(1.0f, 1.0f), G3D::Vector2(1.0f, 1.0f));

		rd->setBlendFunc(G3D::RenderDevice::BLEND_ONE, G3D::RenderDevice::BLEND_ZERO, G3D::RenderDevice::BLENDEQ_ADD);
	}
}
