// Draw.cpp
// Debug and editor drawing: G3D shapes, selection boxes, drag handles and joint markers.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "G3D/Box.h"
#include "G3D/Capsule.h"
#include "G3D/Cylinder.h"
#include "GLG3D/Draw.h"
#include "GLG3D/RenderDevice.h"
#include "AppDraw/Draw.h"
#include "tool/SurfaceTool.h"
#include "AppDraw/DrawAdorn.h"
#include "v8datamodel/Workspace.h"
#include "tool/ResizeTool.h"
#include "v8datamodel/Selection.h"
#include <AppDraw/HitTest.h>
#include "util/Rect.h"
#include "v8tree/ServiceFind.h"

namespace G3D
{
	const int Draw::WIRE_SPHERE_SECTIONS = 26;

	const int Draw::SPHERE_SECTIONS = 40;

	const int Draw::SPHERE_PITCH_SECTIONS = 20;

	const int Draw::SPHERE_YAW_SECTIONS = 40;

	// Draws the outline of a 2D polygon.
	void Draw::poly2DOutline(const Array<Vector2>& polygon, RenderDevice* renderDevice, const Color4& color)
	{
		if (polygon.length() == 0)
		{
			return;
		}

		renderDevice->beginPrimitive(RenderDevice::LINE_STRIP);
		renderDevice->setColor(color);
		for (int i = 0; i < polygon.length(); ++i)
		{
			renderDevice->sendVertex(polygon[i]);
		}
		renderDevice->sendVertex(polygon[0]);
		renderDevice->endPrimitive();
	}

	// Draws a filled 2D polygon.
	void Draw::poly2D(const Array<Vector2>& polygon, RenderDevice* renderDevice, const Color4& color)
	{
		if (polygon.length() == 0)
		{
			return;
		}

		renderDevice->beginPrimitive(RenderDevice::TRIANGLE_FAN);
		renderDevice->setColor(color);
		for (int i = 0; i < polygon.length(); ++i)
		{
			renderDevice->sendVertex(polygon[i]);
		}
		renderDevice->endPrimitive();
	}

	void Draw::axes(
	    RenderDevice* renderDevice, const Color4& xColor, const Color4& yColor, const Color4& zColor, float scale)
	{
		axes(CoordinateFrame(), renderDevice, xColor, yColor, zColor, scale);
	}

	void Draw::arrow(
	    const Vector3& start, const Vector3& direction, RenderDevice* renderDevice, const Color4& color, float scale)
	{
		ray(Ray::fromOriginAndDirection(start, direction), renderDevice, color, scale);
	}

	// Draws labelled x, y and z axis arrows for a coordinate frame.
	void Draw::axes(const CoordinateFrame& cframe, RenderDevice* renderDevice, const Color4& xColor,
	    const Color4& yColor, const Color4& zColor, float scale)
	{
		Vector3 c = cframe.translation;
		Vector3 x = cframe.rotation.getColumn(0).direction() * 2 * scale;
		Vector3 y = cframe.rotation.getColumn(1).direction() * 2 * scale;
		Vector3 z = cframe.rotation.getColumn(2).direction() * 2 * scale;

		Draw::arrow(c, x, renderDevice, xColor, scale);
		Draw::arrow(c, y, renderDevice, yColor, scale);
		Draw::arrow(c, z, renderDevice, zColor, scale);

		// Text label scale
		const float xx = -3;
		const float yy = xx * 1.4f;

		// Project the 3D locations of the labels
		Vector4 xc2D = renderDevice->project(c + x * 1.1f);
		Vector4 yc2D = renderDevice->project(c + y * 1.1f);
		Vector4 zc2D = renderDevice->project(c + z * 1.1f);

		// If coordinates are behind the viewer, transform off screen
		Vector2 x2D = (xc2D.w > 0) ? xc2D.xy() : Vector2(-2000, -2000);
		Vector2 y2D = (yc2D.w > 0) ? yc2D.xy() : Vector2(-2000, -2000);
		Vector2 z2D = (zc2D.w > 0) ? zc2D.xy() : Vector2(-2000, -2000);

		// Compute the size of the labels
		float xS = (xc2D.w > 0) ? clamp(10 * xc2D.w * scale, .1f, 5) : 0;
		float yS = (yc2D.w > 0) ? clamp(10 * yc2D.w * scale, .1f, 5) : 0;
		float zS = (zc2D.w > 0) ? clamp(10 * zc2D.w * scale, .1f, 5) : 0;

		renderDevice->push2D();
		renderDevice->setBlendFunc(RenderDevice::BLEND_SRC_ALPHA, RenderDevice::BLEND_ONE_MINUS_SRC_ALPHA);
		renderDevice->setLineWidth(2);

		renderDevice->beginPrimitive(RenderDevice::LINES);
		// X
		renderDevice->setColor(xColor * 0.8f);
		renderDevice->sendVertex(Vector2(-xx, yy) * xS + x2D);
		renderDevice->sendVertex(Vector2(xx, -yy) * xS + x2D);
		renderDevice->sendVertex(Vector2(xx, yy) * xS + x2D);
		renderDevice->sendVertex(Vector2(-xx, -yy) * xS + x2D);

		// Y
		renderDevice->setColor(yColor * 0.8f);
		renderDevice->sendVertex(Vector2(-xx, yy) * yS + y2D);
		renderDevice->sendVertex(Vector2(0, 0) * yS + y2D);
		renderDevice->sendVertex(Vector2(0, 0) * yS + y2D);
		renderDevice->sendVertex(Vector2(0, -yy) * yS + y2D);
		renderDevice->sendVertex(Vector2(xx, yy) * yS + y2D);
		renderDevice->sendVertex(Vector2(0, 0) * yS + y2D);
		renderDevice->endPrimitive();

		renderDevice->beginPrimitive(RenderDevice::LINE_STRIP);
		// Z
		renderDevice->setColor(zColor * 0.8f);
		renderDevice->sendVertex(Vector2(xx, yy) * zS + z2D);
		renderDevice->sendVertex(Vector2(-xx, yy) * zS + z2D);
		renderDevice->sendVertex(Vector2(xx, -yy) * zS + z2D);
		renderDevice->sendVertex(Vector2(-xx, -yy) * zS + z2D);
		renderDevice->endPrimitive();
		renderDevice->pop2D();
	}

	// Draws a ray as a line with an arrowhead.
	void Draw::ray(const Ray& ray, RenderDevice* renderDevice, const Color4& color, float scale)
	{
		Vector3 tip = ray.origin + ray.direction;
		// Create a coordinate frame at the tip
		Vector3 u = ray.direction.direction();
		Vector3 v;
		if (u.x == 0)
		{
			v = Vector3::unitX();
		}
		else
		{
			v = Vector3::unitY();
		}
		Vector3 w = u.cross(v).direction();
		v = w.cross(u).direction();
		Vector3 back = tip - u * 0.3f * scale;

		RenderDevice::ShadeMode oldShadeMode = renderDevice->shadeMode();
		Color4 oldColor = renderDevice->color();

		renderDevice->setShadeMode(RenderDevice::SHADE_SMOOTH);
		renderDevice->setColor(color);

		float r = scale * .1f;
		// Arrow head.  Need this beginprimitive call to sync up G3D and OpenGL
		renderDevice->beginPrimitive(RenderDevice::TRIANGLES);
		renderDevice->setNormal(u);
		for (int a = 0; a < SPHERE_SECTIONS; ++a)
		{
			float angle0 = a * static_cast<float>(G3D_PI) * 2.0f / SPHERE_SECTIONS;
			float angle1 = (a + 1) * static_cast<float>(G3D_PI) * 2.0f / SPHERE_SECTIONS;
			Vector3 dir0(cos(angle0) * v + sin(angle0) * w);
			Vector3 dir1(cos(angle1) * v + sin(angle1) * w);
			glNormal3fv(dir0);
			glVertex3fv(tip);

			glVertex3fv(back + dir0 * r);

			glNormal3fv(dir1);
			glVertex3fv(back + dir1 * r);
		}
		renderDevice->endPrimitive();
		renderDevice->minGLStateChange(SPHERE_SECTIONS * 5);

		// Back of arrow head
		renderDevice->beforePrimitive();
		glBegin(GL_TRIANGLE_FAN);
		glNormal3fv(-u);
		for (int a = 0; a <= SPHERE_SECTIONS; ++a)
		{
			float angle = a * static_cast<float>(G3D_PI) * 2.0f / SPHERE_SECTIONS;
			Vector3 dir = sin(angle) * v + cos(angle) * w;
			glVertex3fv(back + dir * r);
		}
		glEnd();
		renderDevice->afterPrimitive();
		renderDevice->minGLStateChange(SPHERE_SECTIONS);

		renderDevice->setColor(oldColor);
		renderDevice->setShadeMode(oldShadeMode);
		lineSegment(LineSegment::fromTwoPoints(ray.origin, back), renderDevice, color, scale);
	}

	// Draws a plane as a large disc with wireframe and normal.
	void Draw::plane(const Plane& plane, RenderDevice* renderDevice, const Color4& solidColor, const Color4& wireColor)
	{
		renderDevice->pushState();
		CoordinateFrame cframe0 = renderDevice->getObjectToWorldMatrix();

		Vector3 N, P;

		{
			double d;
			plane.getEquation(N, d);
			P = N * static_cast<float>(d);
		}

		CoordinateFrame cframe1(P);
		cframe1.lookAt(P + N);

		renderDevice->setObjectToWorldMatrix(cframe0 * cframe1);

		renderDevice->setShadeMode(RenderDevice::SHADE_SMOOTH);
		renderDevice->enableTwoSidedLighting();

		if (solidColor.a > 0.0f)
		{
			// Draw concentric circles around the origin.  We break them up to get good depth
			// interpolation and reasonable shading.

			renderDevice->setPolygonOffset(0.7);

			if (solidColor.a < 1.0f)
			{
				renderDevice->setBlendFunc(RenderDevice::BLEND_SRC_ALPHA, RenderDevice::BLEND_ONE_MINUS_SRC_ALPHA);
			}

			renderDevice->setNormal(Vector3::unitZ());
			renderDevice->setColor(solidColor);

			renderDevice->setCullFace(RenderDevice::CULL_NONE);
			// Infinite strip
			const int N = 12;
			float r1 = 100;
			renderDevice->beginPrimitive(RenderDevice::QUAD_STRIP);
			for (int i = 0; i <= N; ++i)
			{
				float a = i * static_cast<float>(G3D_TWO_PI) / N;
				float c = cosf(a);
				float s = sinf(a);

				renderDevice->sendVertex(Vector3(c * r1, s * r1, 0));
				renderDevice->sendVertex(Vector4(c, s, 0, 0));
			}
			renderDevice->endPrimitive();

			// Finite strips.
			float r2 = 0;
			const int M = 4;
			for (int j = 0; j < M; ++j)
			{
				r2 = r1;
				r1 /= 3;
				if (j == M - 1)
				{
					// last pass
					r1 = 0;
				}

				renderDevice->beginPrimitive(RenderDevice::QUAD_STRIP);
				for (int i = 0; i <= N; ++i)
				{
					float a = i * static_cast<float>(G3D_TWO_PI) / N;
					float c = cosf(a);
					float s = sinf(a);

					renderDevice->sendVertex(Vector3(c * r1, s * r1, 0));
					renderDevice->sendVertex(Vector3(c * r2, s * r2, 0));
				}
				renderDevice->endPrimitive();
			}
		}

		if (wireColor.a > 0)
		{
			renderDevice->setBlendFunc(RenderDevice::BLEND_SRC_ALPHA, RenderDevice::BLEND_ONE_MINUS_SRC_ALPHA);

			renderDevice->setLineWidth(1.5);

			renderDevice->beginPrimitive(RenderDevice::LINES);
			renderDevice->setColor(wireColor);
			renderDevice->setNormal(Vector3::unitZ());

			// Lines to infinity
			renderDevice->sendVertex(Vector4(1, 0, 0, 0));
			renderDevice->sendVertex(Vector4(0, 0, 0, 1));

			renderDevice->sendVertex(Vector4(-1, 0, 0, 0));
			renderDevice->sendVertex(Vector4(0, 0, 0, 1));

			renderDevice->sendVertex(Vector4(0, -1, 0, 0));
			renderDevice->sendVertex(Vector4(0, 0, 0, 1));

			renderDevice->sendVertex(Vector4(0, 1, 0, 0));
			renderDevice->sendVertex(Vector4(0, 0, 0, 1));
			renderDevice->endPrimitive();

			renderDevice->setLineWidth(0.5);

			renderDevice->beginPrimitive(RenderDevice::LINES);

			// Horizontal and vertical lines
			const int N = 10;
			const float space = 1;
			const float Ns = N * space;
			for (int x = -N; x <= N; ++x)
			{
				float sx = x * space;
				renderDevice->sendVertex(Vector3(Ns, sx, 0));
				renderDevice->sendVertex(Vector3(-Ns, sx, 0));

				renderDevice->sendVertex(Vector3(sx, Ns, 0));
				renderDevice->sendVertex(Vector3(sx, -Ns, 0));
			}

			renderDevice->endPrimitive();
		}

		renderDevice->popState();
	}

	// Draws a solid and wireframe capsule.
	void Draw::capsule(
	    const Capsule& capsule, RenderDevice* renderDevice, const Color4& solidColor, const Color4& wireColor)
	{
		CoordinateFrame cframe(capsule.getPoint1());

		Vector3 Y = (capsule.getPoint2() - capsule.getPoint1()).direction();
		Vector3 X = (abs(Y.dot(Vector3::unitX())) > 0.9) ? Vector3::unitY() : Vector3::unitX();
		Vector3 Z = X.cross(Y).direction();
		X = Y.cross(Z);
		cframe.rotation.setColumn(0, X);
		cframe.rotation.setColumn(1, Y);
		cframe.rotation.setColumn(2, Z);

		float radius = capsule.getRadius();
		float height = (capsule.getPoint2() - capsule.getPoint1()).magnitude();

		// Always render upright in object space
		Sphere sphere1(Vector3::zero(), radius);
		Sphere sphere2(Vector3(0, height, 0), radius);

		Vector3 top(0, height, 0);

		renderDevice->pushState();

		renderDevice->setObjectToWorldMatrix(renderDevice->getObjectToWorldMatrix() * cframe);
		renderDevice->setShadeMode(RenderDevice::SHADE_SMOOTH);

		if (solidColor.a > 0)
		{
			int numPasses = 1;

			if (solidColor.a < 1)
			{
				// Multiple rendering passes to get front/back blending correct
				renderDevice->setBlendFunc(RenderDevice::BLEND_SRC_ALPHA, RenderDevice::BLEND_ONE_MINUS_SRC_ALPHA);
				numPasses = 2;
				renderDevice->setCullFace(RenderDevice::CULL_FRONT);
				renderDevice->disableDepthWrite();
			}

			renderDevice->setColor(solidColor);
			for (int k = 0; k < numPasses; ++k)
			{
				sphereSection(sphere1, renderDevice, solidColor, false, true);
				sphereSection(sphere2, renderDevice, solidColor, true, false);

				// Cylinder faces
				renderDevice->beginPrimitive(RenderDevice::QUAD_STRIP);
				for (int y = 0; y <= SPHERE_SECTIONS; ++y)
				{
					const float yaw0 = y * static_cast<float>(G3D_PI) * 2.0f / SPHERE_SECTIONS;
					Vector3 v0 = Vector3(cosf(yaw0), 0, sinf(yaw0));

					renderDevice->setNormal(v0);
					renderDevice->sendVertex(v0 * radius);
					renderDevice->sendVertex(v0 * radius + top);
				}
				renderDevice->endPrimitive();

				renderDevice->setCullFace(RenderDevice::CULL_BACK);
			}
		}

		if (wireColor.a > 0)
		{
			renderDevice->enableDepthWrite();
			renderDevice->setBlendFunc(RenderDevice::BLEND_SRC_ALPHA, RenderDevice::BLEND_ONE_MINUS_SRC_ALPHA);

			wireSphereSection(sphere1, renderDevice, wireColor, false, true);
			wireSphereSection(sphere2, renderDevice, wireColor, true, false);

			// Line around center
			renderDevice->setColor(wireColor);
			Vector3 center(0, height / 2, 0);
			renderDevice->setLineWidth(2);
			renderDevice->beginPrimitive(RenderDevice::LINES);
			for (int y = 0; y < WIRE_SPHERE_SECTIONS; ++y)
			{
				const float yaw0 = y * static_cast<float>(G3D_PI) * 2.0f / WIRE_SPHERE_SECTIONS;
				const float yaw1 = (y + 1) * static_cast<float>(G3D_PI) * 2.0f / WIRE_SPHERE_SECTIONS;

				Vector3 v0(cosf(yaw0), 0, sinf(yaw0));
				Vector3 v1(cosf(yaw1), 0, sinf(yaw1));

				renderDevice->setNormal(v0);
				renderDevice->sendVertex(v0 * radius + center);
				renderDevice->setNormal(v1);
				renderDevice->sendVertex(v1 * radius + center);
			}

			// Edge lines
			for (int y = 0; y < 8; ++y)
			{
				const float yaw = y * static_cast<float>(G3D_PI) / 4;
				const Vector3 x(cosf(yaw), 0, sinf(yaw));

				renderDevice->setNormal(x);
				renderDevice->sendVertex(x * radius);
				renderDevice->sendVertex(x * radius + top);
			}
			renderDevice->endPrimitive();
		}

		renderDevice->popState();
	}

	// Draws a solid and wireframe cylinder.
	void Draw::cylinder(
	    const Cylinder& cylinder, RenderDevice* renderDevice, const Color4& solidColor, const Color4& wireColor)
	{
		CoordinateFrame cframe;

		cylinder.getReferenceFrame(cframe);

		float radius = cylinder.radius();
		float height = cylinder.height();

		// Always render upright in object space
		Vector3 bot(0, -height / 2, 0);
		Vector3 top(0, height / 2, 0);

		renderDevice->pushState();

		renderDevice->setObjectToWorldMatrix(renderDevice->getObjectToWorldMatrix() * cframe);
		renderDevice->setShadeMode(RenderDevice::SHADE_SMOOTH);

		if (solidColor.a > 0)
		{
			int numPasses = 1;

			if (solidColor.a < 1)
			{
				// Multiple rendering passes to get front/back blending correct
				renderDevice->setBlendFunc(RenderDevice::BLEND_SRC_ALPHA, RenderDevice::BLEND_ONE_MINUS_SRC_ALPHA);
				numPasses = 2;
				renderDevice->setCullFace(RenderDevice::CULL_FRONT);
				renderDevice->disableDepthWrite();
			}

			renderDevice->setColor(solidColor);
			for (int k = 0; k < numPasses; ++k)
			{
				// Top
				renderDevice->beginPrimitive(RenderDevice::TRIANGLE_FAN);
				renderDevice->setNormal(Vector3::unitY());
				renderDevice->sendVertex(top);
				for (int y = 0; y <= SPHERE_SECTIONS; ++y)
				{
					const float yaw0 = -y * static_cast<float>(G3D_PI) * 2.0f / SPHERE_SECTIONS;
					Vector3 v0 = Vector3(cosf(yaw0), 0, sinf(yaw0));

					renderDevice->sendVertex(v0 * radius + top);
				}
				renderDevice->endPrimitive();

				// Bottom
				renderDevice->beginPrimitive(RenderDevice::TRIANGLE_FAN);
				renderDevice->setNormal(-Vector3::unitY());
				renderDevice->sendVertex(bot);
				for (int y = 0; y <= SPHERE_SECTIONS; ++y)
				{
					const float yaw0 = y * static_cast<float>(G3D_PI) * 2.0f / SPHERE_SECTIONS;
					Vector3 v0 = Vector3(cosf(yaw0), 0, sinf(yaw0));

					renderDevice->sendVertex(v0 * radius + bot);
				}
				renderDevice->endPrimitive();

				// Cylinder faces
				renderDevice->beginPrimitive(RenderDevice::QUAD_STRIP);
				for (int y = 0; y <= SPHERE_SECTIONS; ++y)
				{
					const float yaw0 = y * static_cast<float>(G3D_PI) * 2.0f / SPHERE_SECTIONS;
					Vector3 v0 = Vector3(cosf(yaw0), 0, sinf(yaw0));

					renderDevice->setNormal(v0);
					renderDevice->sendVertex(v0 * radius + bot);
					renderDevice->sendVertex(v0 * radius + top);
				}
				renderDevice->endPrimitive();

				renderDevice->setCullFace(RenderDevice::CULL_BACK);
			}
		}

		if (wireColor.a > 0)
		{
			renderDevice->enableDepthWrite();
			renderDevice->setBlendFunc(RenderDevice::BLEND_SRC_ALPHA, RenderDevice::BLEND_ONE_MINUS_SRC_ALPHA);

			// Line around center
			renderDevice->setColor(wireColor);
			renderDevice->setLineWidth(2);
			renderDevice->beginPrimitive(RenderDevice::LINES);
			for (int z = 0; z < 3; ++z)
			{
				Vector3 center(0, 0.0, 0);
				for (int y = 0; y < WIRE_SPHERE_SECTIONS; ++y)
				{
					const float yaw0 = y * static_cast<float>(G3D_PI) * 2.0f / WIRE_SPHERE_SECTIONS;
					const float yaw1 = (y + 1) * static_cast<float>(G3D_PI) * 2.0f / WIRE_SPHERE_SECTIONS;

					Vector3 v0(cos(yaw0), 0, sin(yaw0));
					Vector3 v1(cos(yaw1), 0, sin(yaw1));

					renderDevice->setNormal(v0);
					renderDevice->sendVertex(v0 * radius + center);
					renderDevice->setNormal(v1);
					renderDevice->sendVertex(v1 * radius + center);
				}
			}

			// Edge lines
			for (int y = 0; y < 8; ++y)
			{
				const float yaw = y * static_cast<float>(G3D_PI) / 4;
				const Vector3 x(cos(yaw), 0, sin(yaw));
				const Vector3 xr = x * radius;

				// Side
				renderDevice->setNormal(x);
				renderDevice->sendVertex(xr + bot);
				renderDevice->sendVertex(xr + top);

				// Top
				renderDevice->setNormal(Vector3::unitY());
				renderDevice->sendVertex(top);
				renderDevice->sendVertex(xr + top);

				// Bottom
				renderDevice->setNormal(Vector3::unitY());
				renderDevice->sendVertex(bot);
				renderDevice->sendVertex(xr + bot);
			}
			renderDevice->endPrimitive();
		}

		renderDevice->popState();
	}

	// Draws the vertex normals of a mesh as short lines.
	void Draw::vertexNormals(
	    const MeshAlg::Geometry& geometry, RenderDevice* renderDevice, const Color4& color, float scale)
	{
		renderDevice->pushState();
		renderDevice->setColor(color);
		renderDevice->setBlendFunc(RenderDevice::BLEND_SRC_ALPHA, RenderDevice::BLEND_ONE_MINUS_SRC_ALPHA);

		const Array<Vector3>& vertexArray = geometry.vertexArray;
		const Array<Vector3>& normalArray = geometry.normalArray;

		const float D = clamp(5.0f / ::powf(static_cast<float>(vertexArray.size()), 0.25f), 0.1f, .8f) * scale;

		renderDevice->setLineWidth(1);
		renderDevice->beginPrimitive(RenderDevice::LINES);
		for (int v = 0; v < vertexArray.size(); ++v)
		{
			renderDevice->sendVertex(vertexArray[v] + normalArray[v] * D);
			renderDevice->sendVertex(vertexArray[v]);
		}
		renderDevice->endPrimitive();

		renderDevice->setLineWidth(2);
		renderDevice->beginPrimitive(RenderDevice::LINES);
		for (int v = 0; v < vertexArray.size(); ++v)
		{
			renderDevice->sendVertex(vertexArray[v] + normalArray[v] * D * .96f);
			renderDevice->sendVertex(vertexArray[v] + normalArray[v] * D * .84f);
		}
		renderDevice->endPrimitive();

		renderDevice->setLineWidth(3);
		renderDevice->beginPrimitive(RenderDevice::LINES);
		for (int v = 0; v < vertexArray.size(); ++v)
		{
			renderDevice->sendVertex(vertexArray[v] + normalArray[v] * D * .92f);
			renderDevice->sendVertex(vertexArray[v] + normalArray[v] * D * .84f);
		}
		renderDevice->endPrimitive();
		renderDevice->popState();
	}

	// Draws a direction line at each of a set of vertices.
	void Draw::vertexVectors(const Array<Vector3>& vertexArray, const Array<Vector3>& directionArray,
	    RenderDevice* renderDevice, const Color4& color, float scale)
	{
		renderDevice->pushState();
		renderDevice->setColor(color);
		renderDevice->setBlendFunc(RenderDevice::BLEND_SRC_ALPHA, RenderDevice::BLEND_ONE_MINUS_SRC_ALPHA);

		const float D = clamp(5.0f / ::powf(static_cast<float>(vertexArray.size()), 0.25f), 0.1f, 0.8f) * scale;

		renderDevice->setLineWidth(1);
		renderDevice->beginPrimitive(RenderDevice::LINES);
		for (int v = 0; v < vertexArray.size(); ++v)
		{
			renderDevice->sendVertex(vertexArray[v] + directionArray[v] * D);
			renderDevice->sendVertex(vertexArray[v]);
		}
		renderDevice->endPrimitive();

		renderDevice->setLineWidth(2);
		renderDevice->beginPrimitive(RenderDevice::LINES);
		for (int v = 0; v < vertexArray.size(); ++v)
		{
			renderDevice->sendVertex(vertexArray[v] + directionArray[v] * D * .96f);
			renderDevice->sendVertex(vertexArray[v] + directionArray[v] * D * .84f);
		}
		renderDevice->endPrimitive();

		renderDevice->setLineWidth(3);
		renderDevice->beginPrimitive(RenderDevice::LINES);
		for (int v = 0; v < vertexArray.size(); ++v)
		{
			renderDevice->sendVertex(vertexArray[v] + directionArray[v] * D * .92f);
			renderDevice->sendVertex(vertexArray[v] + directionArray[v] * D * .84f);
		}
		renderDevice->endPrimitive();
		renderDevice->popState();
	}

	// Draws a long line through a point.
	void Draw::line(const Line& line, RenderDevice* renderDevice, const Color4& color)
	{
		renderDevice->pushState();
		renderDevice->setShadeMode(RenderDevice::SHADE_SMOOTH);
		renderDevice->setColor(color);
		renderDevice->setLineWidth(2);
		renderDevice->setDepthTest(RenderDevice::DEPTH_LEQUAL);
		renderDevice->setBlendFunc(RenderDevice::BLEND_SRC_ALPHA, RenderDevice::BLEND_ONE_MINUS_SRC_ALPHA);

		Vector3 v0 = line.point();
		Vector3 d = line.direction();
		renderDevice->beginPrimitive(RenderDevice::LINE_STRIP);
		// Off to infinity
		renderDevice->sendVertex(Vector4(-d, 0));

		for (int i = -10; i <= 10; i += 2)
		{
			renderDevice->sendVertex(v0 + d * static_cast<float>(i) * 100.0f);
		}

		// Off to infinity
		renderDevice->sendVertex(Vector4(d, 0));
		renderDevice->endPrimitive();
		renderDevice->popState();
	}

	// Draws a line segment with a width that follows perspective.
	void Draw::lineSegment(const LineSegment& lineSegment, RenderDevice* renderDevice, const Color4& color, float scale)
	{
		renderDevice->pushState();

		renderDevice->setShadeMode(RenderDevice::SHADE_SMOOTH);
		renderDevice->setColor(color);

		// Compute perspective line width
		Vector3 v0 = lineSegment.endPoint(0);
		Vector3 v1 = lineSegment.endPoint(1);

		Vector4 s0 = renderDevice->project(v0);
		Vector4 s1 = renderDevice->project(v1);

		float L = 2 * scale;
		if ((s0.w > 0) && (s1.w > 0))
		{
			L = 15.0f * (s0.w + s1.w) / 2.0f;
		}
		else if (s0.w > 0)
		{
			L = max(15 * s0.w, 10.0f);
		}
		else if (s1.w > 0)
		{
			L = max(15.0f * s1.w, 10.0f);
		}

		renderDevice->setLineWidth(L);

		// Find the object space vector perpendicular to the line
		// that points closest to the eye.
		Vector3 eye = renderDevice->getObjectToWorldMatrix().pointToObjectSpace(
		    renderDevice->getCameraToWorldMatrix().translation);
		Vector3 E = eye - v0;
		Vector3 V = v1 - v0;
		Vector3 U = E.cross(V);
		Vector3 N = V.cross(U).direction();

		renderDevice->setDepthTest(RenderDevice::DEPTH_LEQUAL);
		renderDevice->setBlendFunc(RenderDevice::BLEND_SRC_ALPHA, RenderDevice::BLEND_ONE_MINUS_SRC_ALPHA);

		renderDevice->beginPrimitive(RenderDevice::LINES);
		renderDevice->setNormal(N);
		renderDevice->sendVertex(v0);
		renderDevice->sendVertex(v1);
		renderDevice->endPrimitive();
		renderDevice->popState();
	}

	void Draw::box(const AABox& _box, RenderDevice* renderDevice, const Color4& solidColor, const Color4& wireColor)
	{
		box(_box.toBox(), renderDevice, solidColor, wireColor);
	}

	// Draws a box with solid faces and wireframe edges.
	void Draw::box(const Box& box, RenderDevice* renderDevice, const Color4& solidColor, const Color4& wireColor)
	{
		renderDevice->pushState();
		renderDevice->setShadeMode(RenderDevice::SHADE_SMOOTH);

		if (solidColor.a > 0)
		{
			int numPasses = 1;

			if (solidColor.a < 1)
			{
				// Multiple rendering passes to get front/back blending correct
				renderDevice->setBlendFunc(RenderDevice::BLEND_SRC_ALPHA, RenderDevice::BLEND_ONE_MINUS_SRC_ALPHA);
				numPasses = 2;
				renderDevice->setCullFace(RenderDevice::CULL_FRONT);
				renderDevice->disableDepthWrite();
			}
			else
			{
				renderDevice->setCullFace(RenderDevice::CULL_BACK);
			}

			renderDevice->setColor(solidColor);
			for (int k = 0; k < numPasses; ++k)
			{
				renderDevice->beginPrimitive(RenderDevice::QUADS);
				for (int i = 0; i < 6; ++i)
				{
					Vector3 v0, v1, v2, v3;
					box.getFaceCorners(i, v0, v1, v2, v3);

					Vector3 n = (v1 - v0).cross(v3 - v0);
					renderDevice->setNormal(n.direction());
					renderDevice->sendVertex(v0);
					renderDevice->sendVertex(v1);
					renderDevice->sendVertex(v2);
					renderDevice->sendVertex(v3);
				}
				renderDevice->endPrimitive();
				renderDevice->setCullFace(RenderDevice::CULL_BACK);
			}
		}

		if (wireColor.a > 0)
		{
			renderDevice->enableDepthWrite();
			renderDevice->setBlendFunc(RenderDevice::BLEND_SRC_ALPHA, RenderDevice::BLEND_ONE_MINUS_SRC_ALPHA);
			renderDevice->setColor(wireColor);
			renderDevice->setLineWidth(2);

			Vector3 c = box.getCenter();
			Vector3 v;

			// Wire frame
			renderDevice->setDepthTest(RenderDevice::DEPTH_LEQUAL);
			renderDevice->beginPrimitive(RenderDevice::LINES);

			// Front and back
			for (int i = 0; i < 8; i += 4)
			{
				for (int j = 0; j < 4; ++j)
				{
					v = box.getCorner(i + j);
					renderDevice->setNormal((v - c).direction());
					renderDevice->sendVertex(v);

					v = box.getCorner(i + ((j + 1) % 4));
					renderDevice->setNormal((v - c).direction());
					renderDevice->sendVertex(v);
				}
			}

			// Sides
			for (int i = 0; i < 4; ++i)
			{
				v = box.getCorner(i);
				renderDevice->setNormal((v - c).direction());
				renderDevice->sendVertex(v);

				v = box.getCorner(i + 4);
				renderDevice->setNormal((v - c).direction());
				renderDevice->sendVertex(v);
			}

			renderDevice->endPrimitive();
		}
		renderDevice->popState();
	}

	// Draws the wireframe circles of all or half a sphere.
	void Draw::wireSphereSection(
	    const Sphere& sphere, RenderDevice* renderDevice, const Color4& color, bool top, bool bottom)
	{
		int sections = WIRE_SPHERE_SECTIONS;
		int start = top ? 0 : (sections / 2);
		int stop = bottom ? sections : (sections / 2);

		renderDevice->pushState();
		renderDevice->setShadeMode(RenderDevice::SHADE_SMOOTH);
		renderDevice->setColor(color);
		renderDevice->setLineWidth(2);
		renderDevice->setDepthTest(RenderDevice::DEPTH_LEQUAL);
		renderDevice->setCullFace(RenderDevice::CULL_BACK);
		renderDevice->setBlendFunc(RenderDevice::BLEND_SRC_ALPHA, RenderDevice::BLEND_ONE_MINUS_SRC_ALPHA);

		float radius = sphere.radius;
		const Vector3& center = sphere.center;

		// Wire frame
		for (int y = 0; y < 8; ++y)
		{
			const float yaw = y * static_cast<float>(G3D_PI) / 4;
			const Vector3 x(cos(yaw) * radius, 0, sin(yaw) * radius);
			//const Vector3 z(-sin(yaw) * radius, 0, cos(yaw) * radius);

			renderDevice->beginPrimitive(RenderDevice::LINE_STRIP);
			for (int p = start; p <= stop; ++p)
			{
				const float pitch0 = p * static_cast<float>(G3D_PI) / (sections * 0.5f);

				Vector3 v0 = cosf(pitch0) * x + Vector3::unitY() * radius * sinf(pitch0);
				renderDevice->setNormal(v0.direction());
				renderDevice->sendVertex(v0 + center);
			}
			renderDevice->endPrimitive();
		}

		int a = bottom ? -1 : 0;
		int b = top ? 1 : 0;
		for (int p = a; p <= b; ++p)
		{
			const float pitch = p * static_cast<float>(G3D_PI) / 6;

			renderDevice->beginPrimitive(RenderDevice::LINE_STRIP);
			for (int y = 0; y <= sections; ++y)
			{
				const float yaw0 = y * static_cast<float>(G3D_PI) / (WIRE_SPHERE_SECTIONS / 2);
				Vector3 v0 = Vector3(cos(yaw0) * cos(pitch), sin(pitch), sin(yaw0) * cos(pitch)) * radius;
				renderDevice->setNormal(v0.direction());
				renderDevice->sendVertex(v0 + center);
			}
			renderDevice->endPrimitive();
		}

		renderDevice->popState();
	}

	// Draws a solid sphere or hemisphere from a cached vertex array.
	void Draw::sphereSection(
	    const Sphere& sphere, RenderDevice* renderDevice, const Color4& color, bool top, bool bottom)
	{
		// The first time this is invoked we create a series of quad strips in a vertex array.
		// Future calls then render from the array.

		CoordinateFrame cframe = renderDevice->getObjectToWorldMatrix();

		// Auto-normalization will take care of normal length
		cframe.translation += cframe.rotation * sphere.center;
		cframe.rotation = cframe.rotation * sphere.radius;

		// Track enable bits individually instead of using slow glPush
		bool resetNormalize = false;
		bool usedRescaleNormal = false;
		if (GLCaps::supports("GL_EXT_rescale_normal"))
		{
			// Switch to using GL_RESCALE_NORMAL, which should be slightly faster.
			resetNormalize = (glIsEnabled(GL_NORMALIZE) == GL_TRUE);
			usedRescaleNormal = true;
			glDisable(GL_NORMALIZE);
			glEnable(GL_RESCALE_NORMAL);
		}

		renderDevice->pushState();
		renderDevice->setObjectToWorldMatrix(cframe);

		renderDevice->setColor(color);
		renderDevice->setShadeMode(RenderDevice::SHADE_SMOOTH);

		static bool initialized = false;
		static VAR vbuffer;
		static Array<uint16> stripIndexArray;

		if (!initialized)
		{
			// The normals are the same as the vertices for a sphere
			Array<Vector3> vertex;

			stripIndexArray.resize(
			    iFloor((G3D_PI / static_cast<float>(SPHERE_PITCH_SECTIONS)) + 2 * (G3D_PI * 2.0 / SPHERE_YAW_SECTIONS)));

			int i = 0;

			for (int p = 0; p < SPHERE_PITCH_SECTIONS; ++p)
			{
				const float pitch0 = p * static_cast<float>(G3D_PI) / SPHERE_PITCH_SECTIONS;
				const float pitch1 = (p + 1) * static_cast<float>(G3D_PI) / SPHERE_PITCH_SECTIONS;

				const float sp0 = sin(pitch0);
				const float sp1 = sin(pitch1);
				const float cp0 = cos(pitch0);
				const float cp1 = cos(pitch1);

				for (int y = 0; y <= SPHERE_YAW_SECTIONS; ++y)
				{
					const float yaw = -y * static_cast<float>(G3D_PI) * 2.0f / SPHERE_YAW_SECTIONS;

					const float cy = cos(yaw);
					const float sy = sin(yaw);

					const Vector3 v0(cy * sp0, cp0, sy * sp0);
					const Vector3 v1(cy * sp1, cp1, sy * sp1);

					vertex.append(v0, v1);
					stripIndexArray.append(i, i + 1);
					i += 2;
				}

				const Vector3& degen = Vector3(1.0f * sp1, cp1, 0.0f * sp1);

				vertex.append(degen, degen);
				stripIndexArray.append(i, i + 1);
				i += 2;
			}

			VARAreaRef area = VARArea::create(vertex.size() * sizeof(Vector3), VARArea::WRITE_ONCE);
			vbuffer = VAR(vertex, area);
			initialized = true;
		}

		renderDevice->beginIndexedPrimitives();
		renderDevice->setNormalArray(vbuffer);
		renderDevice->setVertexArray(vbuffer);
		if (top)
		{
			renderDevice->sendIndices(
			    RenderDevice::QUAD_STRIP, (stripIndexArray.length() / 2), stripIndexArray.getCArray());
		}
		if (bottom)
		{
			renderDevice->sendIndices(RenderDevice::QUAD_STRIP, (stripIndexArray.length() / 2),
			    stripIndexArray.getCArray() + (stripIndexArray.length() / 2));
		}
		renderDevice->endIndexedPrimitives();

		renderDevice->popState();

		if (usedRescaleNormal)
		{
			glDisable(GL_RESCALE_NORMAL);
			if (resetNormalize)
			{
				glEnable(GL_NORMALIZE);
			}
		}
	}

	// Draws a solid and wireframe sphere.
	void Draw::sphere(
	    const Sphere& sphere, RenderDevice* renderDevice, const Color4& solidColor, const Color4& wireColor)
	{
		if (solidColor.a > 0)
		{
			renderDevice->pushState();

			int numPasses = 1;

			if (solidColor.a < 1)
			{
				numPasses = 2;
				renderDevice->setCullFace(RenderDevice::CULL_FRONT);
				renderDevice->setBlendFunc(RenderDevice::BLEND_SRC_ALPHA, RenderDevice::BLEND_ONE_MINUS_SRC_ALPHA);
				renderDevice->disableDepthWrite();
			}
			else
			{
				renderDevice->setCullFace(RenderDevice::CULL_BACK);
			}

			if (wireColor.a > 0)
			{
				renderDevice->setPolygonOffset(3);
			}

			for (int k = 0; k < numPasses; ++k)
			{
				sphereSection(sphere, renderDevice, solidColor, true, true);
				renderDevice->setCullFace(RenderDevice::CULL_BACK);
			}
			renderDevice->popState();
		}

		if (wireColor.a > 0)
		{
			wireSphereSection(sphere, renderDevice, wireColor, true, true);
		}
	}

	// Draws an image stretched over the whole screen.
	void Draw::fullScreenImage(const GImage& im, RenderDevice* renderDevice)
	{
		debugAssert(im.channels == 3 || im.channels == 4);
		renderDevice->push2D();
		glPixelZoom(
		    static_cast<float>(renderDevice->getWidth()) / static_cast<float>(im.width), -static_cast<float>(renderDevice->getHeight()) / static_cast<float>(im.height));
		glRasterPos4d(0.0, 0.0, 0.0, 1.0);

		glPushClientAttrib(GL_CLIENT_PIXEL_STORE_BIT);

		glPixelStorei(GL_PACK_ALIGNMENT, 1);
		glDrawPixels(
		    im.width, im.height, (im.channels == 3) ? GL_RGB : GL_RGBA, GL_UNSIGNED_BYTE, (const GLvoid*)im.byte());

		glPopClientAttrib();
		renderDevice->pop2D();
	}

	// Draws a textured rectangle from per-unit texture coordinate scales.
	void Draw::rect2D(const Rect2D& rect, RenderDevice* rd, const Color4& color, const Vector2& texCoord0,
	    const Vector2& texCoord1, const Vector2& texCoord2, const Vector2& texCoord3)
	{
		Draw::rect2D(rect, rd, color, Rect2D::xywh(0, 0, texCoord0.x, texCoord0.y),
		    Rect2D::xywh(0, 0, texCoord1.x, texCoord1.y), Rect2D::xywh(0, 0, texCoord2.x, texCoord2.y),
		    Rect2D::xywh(0, 0, texCoord3.x, texCoord3.y));
	}

	// Draws a rectangle with up to four sets of texture coordinates.
	void Draw::rect2D(const Rect2D& rect, RenderDevice* rd, const Color4& color, const Rect2D& texCoord0,
	    const Rect2D& texCoord1, const Rect2D& texCoord2, const Rect2D& texCoord3)
	{
		const Rect2D* tx[4];
		tx[0] = &texCoord0;
		tx[1] = &texCoord1;
		tx[2] = &texCoord2;
		tx[3] = &texCoord3;

		int N = iMin(4, GLCaps::numTextureCoords());

		rd->pushState();
		rd->setColor(color);
		rd->beginPrimitive(RenderDevice::QUADS);
		for (int i = 0; i < 4; ++i)
		{
			for (int t = 0; t < N; ++t)
			{
				rd->setTexCoord(t, tx[t]->corner(i));
			}
			rd->sendVertex(rect.corner(i));
		}
		rd->endPrimitive();
		rd->popState();
	}

	// Draws a textured rectangle without saving render state.
	void Draw::fastRect2D(const Rect2D& rect, RenderDevice* rd, const Color4& color)
	{
		rd->setColor(color);
		// Use begin primitive in case there are any
		// lazy state changes pending.
		rd->beginPrimitive(RenderDevice::QUADS);

		glTexCoord2f(0, 0);
		glVertex2f(rect.x0(), rect.y0());

		glTexCoord2f(0, 1);
		glVertex2f(rect.x0(), rect.y1());

		glTexCoord2f(1, 1);
		glVertex2f(rect.x1(), rect.y1());

		glTexCoord2f(1, 0);
		glVertex2f(rect.x1(), rect.y0());

		rd->endPrimitive();

		// Record the cost of the raw OpenGL calls
		rd->minGLStateChange(8);
	}

	// Draws a beveled border around a rectangle.
	void Draw::rect2DBorder(
	    const class Rect2D& rect, RenderDevice* rd, const Color4& color, float outerBorder, float innerBorder)
	{
		//
		//
		//   **************************************
		//   **                                  **
		//   * **                              ** *
		//   *   ******************************   *
		//   *   *                            *   *
		//
		//
		const Rect2D outer = rect.border(outerBorder);
		const Rect2D inner = rect.border(-innerBorder);

		rd->pushState();
		rd->setColor(color);
		rd->beginPrimitive(RenderDevice::QUAD_STRIP);

		for (int i = 0; i < 5; ++i)
		{
			int j = i % 4;
			rd->sendVertex(outer.corner(j));
			rd->sendVertex(inner.corner(j));
		}

		rd->endPrimitive();
		rd->popState();
	}

	// Draws a camera frustum with solid and wire colors.
	void Draw::frustum(const class GCamera::Frustum& frustum, RenderDevice* rd, const Color4& color, const Color4& wire)
	{
		// Draw edges
		rd->pushState();

		if (wire.a > 0)
		{
			rd->setColor(wire);
			for (int f = 0; f < frustum.faceArray.size(); ++f)
			{
				rd->beginPrimitive(RenderDevice::LINE_STRIP);
				for (int v = 0; v < 5; ++v)
				{
					rd->sendVertex(frustum.vertexPos[frustum.faceArray[f].vertexIndex[v % 4]]);
				}
				rd->endPrimitive();
			}
		}

		rd->setDepthWrite(false);
		rd->setCullFace(RenderDevice::CULL_NONE);
		rd->enableTwoSidedLighting();
		rd->setBlendFunc(RenderDevice::BLEND_SRC_ALPHA, RenderDevice::BLEND_ONE_MINUS_SRC_ALPHA);
		rd->setColor(color);
		rd->beginPrimitive(RenderDevice::QUADS);
		for (int f = 0; f < frustum.faceArray.size(); ++f)
		{
			rd->setNormal(frustum.faceArray[f].plane.normal());
			for (int v = 0; v < 4; ++v)
			{
				rd->sendVertex(frustum.vertexPos[frustum.faceArray[f].vertexIndex[v]]);
			}
		}
		rd->endPrimitive();

		rd->popState();
		// TODO:face colors
	}
}

namespace RBX
{
	// Draws the hinge or motor adornment on each constraint surface of a part.
	void Draw::adornSurfaces(const Part& part, Adorn* adorn, const G3D::Color3& controllerColor)
	{
		for (int i = 0; i < 6; i++)
		{
			SurfaceType type = part.surfaceType[i];
			if (type >= ROTATE && type <= ROTATE_P)
			{
				Draw::constraint(part, adorn, i, controllerColor);
			}
		}
	}

	// Draws a part's surface adornments, plus spokes on cylinders.
	void Draw::partAdorn(const Part& part, Adorn* adorn, const G3D::Color3& controllerColor)
	{
		adornSurfaces(part, adorn, controllerColor);

		if (part.type == Part::CYLINDER_PART)
		{
			adorn->setObjectToWorldMatrix(part.coordinateFrame);

			G3D::Vector3 size = part.gridSize;
			spokes(size.z * 0.5, size.x, adorn);
		}
	}

	// Draws spokes on a rotating joint marker.
	void Draw::spokes(float radius, float axis, Adorn* adorn)
	{
		float halfAxis = axis * 0.51f;
		float subRadius = radius * 0.7f;

		for (int i = 0; i < 2; i++)
		{
			float x = (i == 0) ? halfAxis : -halfAxis;
			float ccw = i ? -1.0f : 1.0f;

			for (int j = 0; j < 2; j++)
			{
				float y = (j == 0) ? subRadius : 0.1f;
				float z = (j == 0) ? 0.1f : subRadius;

				adorn->quad(G3D::Vector3(x, y * ccw, z), G3D::Vector3(x, -y * ccw, z), G3D::Vector3(x, -y * ccw, -z),
				    G3D::Vector3(x, y * ccw, -z), G3D::Color4(0.5f, 0.5f, 0.5f, 1.0f));
			}
		}
	}

	// Draws the joint marker for a part face according to its surface type.
	void Draw::constraint(const Part& part, Adorn* adorn, int face, const G3D::Color3& controllerColor)
	{
		SurfaceType surfaceType = part.surfaceType[face];

		G3D::Vector3 halfSize = part.gridSize * 0.5f;

		const G3D::Matrix3& rot = Math::getAxisRotationMatrix(face);

		G3D::Vector3 relativeTranslation;

		int axis = face % 3;
		float posNeg = (face > 2) ? -1.0f : 1.0f;

		relativeTranslation[axis] = halfSize[axis] * posNeg;

		G3D::CoordinateFrame translation(rot, relativeTranslation);
		G3D::CoordinateFrame newObject = part.coordinateFrame * translation;

		adorn->setObjectToWorldMatrix(newObject);
		adorn->cylinderAlongX(0.2f, 1.0f, G3D::Color3::yellow(), G3D::Color4::clear());

		if (surfaceType == ROTATE_V || surfaceType == ROTATE_P)
		{
			adorn->cylinderAlongX(0.4f, 0.25f, controllerColor, G3D::Color4::clear());
		}
	}

	const G3D::Color3& Draw::selectColor()
	{
		static G3D::Color3 c(0.1f, 0.6f, 1.0f);
		return c;
	}

	// Draws a selection outline around a part.
	void Draw::selectionBox(const Part& part, Adorn* adorn, const G3D::Color4& selectColor)
	{
		adorn->setObjectToWorldMatrix(part.coordinateFrame);

		G3D::Vector3 halfSize = part.gridSize * 0.5;

		const float offset = 0.15f;

		for (int ix = 0; ix < 3; ix++)
		{
			int iy = (ix + 1) % 3;
			int iz = (ix + 2) % 3;

			for (int d2 = -1; d2 < 2; d2 += 2)
			{
				for (int d3 = -1; d3 < 2; d3 += 2)
				{
					G3D::Vector3 p0;
					G3D::Vector3 p1;

					p0[ix] = -halfSize[ix] - offset;
					p0[iy] = d2 * halfSize[iy] - offset;
					p0[iz] = d3 * halfSize[iz] - offset;

					p1[ix] = halfSize[ix] + offset;
					p1[iy] = d2 * halfSize[iy] + offset;
					p1[iz] = d3 * halfSize[iz] + offset;

					adorn->box(G3D::AABox(p0, p1), selectColor, G3D::Color4::clear());
				}
			}
		}
	}

	void Draw::selectionBox(const Part& part, Adorn* adorn, SelectState selectState)
	{
		Draw::selectionBox(part, adorn, (selectState == SELECT_NORMAL) ? Draw::selectColor() : G3D::Color3::orange());
	}

	// Draws a coloured border around one face of a part.
	void DrawAdorn::partSurface(const Part& part, int surfaceId, Adorn* adorn, const G3D::Color4& color)
	{
		adorn->setObjectToWorldMatrix(part.coordinateFrame);
		G3D::Vector3 halfRealSize = part.gridSize * 0.5f;

		surfaceBorder(adorn, halfRealSize, 0.2f, surfaceId, color);
	}

	const G3D::Color3& DrawAdorn::resizeColor()
	{
		static G3D::Color3 c(0.1f, 0.6f, 1.0f);
		return c;
	}

	// Draws 2D resize handles on each selected part.
	void ResizeTool::render2d(Adorn* adorn)
	{
		ServiceClient<Selection> selection(static_cast<Instance*>(workspace));
		std::vector<boost::shared_ptr<Instance> >::const_iterator it;
		for (it = selection->selection->begin(); it != selection->selection->end(); ++it)
		{
			if (PartInstance* part = dynamic_cast<PartInstance*>(it->get()))
			{
				DrawAdorn::handles2d(part->getPartSizeXml(), part->getCoordinateFrame(), workspace->getGCamera(), adorn,
				    DrawAdorn::resizeColor());
			}
		}
	}

	// Draws 3D drag handles on the six sides of a box.
	void DrawAdorn::handles3d(const G3D::Vector3& size, const G3D::CoordinateFrame& frame, Adorn* adorn,
	    HandleType type, const G3D::Vector3& camera)
	{
		G3D::Vector3 halfSize = size * 0.5f;
		for (int side = 0; side < 2; ++side)
		{
			float sign = side < 1.0f ? -1.0f : 1.0f;
			for (int axis = 0; axis < 3; ++axis)
			{
				switch (type)
				{
					case HANDLE_RESIZE:
					case HANDLE_VELOCITY:
					{
						G3D::Vector3 point(0, 0, 0);
						point[axis] = (halfSize[axis] + 3.0f) * sign;
						G3D::Vector3 worldPoint = frame.pointToWorldSpace(point);
						float radius = HitTest::distanceToHandleRadius(camera, worldPoint);
						adorn->setObjectToWorldMatrix(G3D::CoordinateFrame(worldPoint));
						adorn->sphere(G3D::Sphere(G3D::Vector3::zero(), radius), resizeColor(), G3D::Color4::clear());
						break;
					}
					case HANDLE_MOVE:
					{
						G3D::Ray ray;
						ray.origin[axis] = halfSize[axis] * sign;
						ray.direction[axis] = sign * 3.5f;
						G3D::Vector3 worldPoint = frame.pointToWorldSpace(ray.origin);
						float scale = HitTest::distanceToHandleRadius(camera, worldPoint) * 4.0f;
						adorn->setObjectToWorldMatrix(frame);
						adorn->ray(ray, G3D::Color3::orange(), scale);
						break;
					}
					default:
					{
						G3D::Vector3 point(0, 0, 0);
						point[axis] = (halfSize[axis] + 4.0f) * sign;
						adorn->setObjectToWorldMatrix(G3D::CoordinateFrame(frame.translation + point));
						cylinder(adorn, frame, 0, 1.0f, 0.5f, G3D::Color3::red());
						break;
					}
				}
			}
		}
	}

	// Draws screen-space handle dots outside each side of a box.
	void DrawAdorn::handles2d(const G3D::Vector3& size, const G3D::CoordinateFrame& frame, const G3D::GCamera& camera,
	    Adorn* adorn, const G3D::Color3& color)
	{
		G3D::Vector3 halfSize = size * 0.5f;
		for (int side = 0; side < 2; ++side)
		{
			float sign = side < 1.0f ? -1.0f : 1.0f;
			for (int axis = 0; axis < 3; ++axis)
			{
				G3D::Vector3 point(0, 0, 0);
				point[axis] = (halfSize[axis] + 3.0f) * sign;
				G3D::Vector2 screen = camera.project(frame.pointToWorldSpace(point), adorn->getViewport()).xy();
				adorn->rect2d(Rect::fromCenterSize(screen, 6.0f).toRect2D(), color);
			}
		}
	}

	// Draws a cylinder along the chosen axis of a frame.
	void DrawAdorn::cylinder(Adorn* adorn, const G3D::CoordinateFrame& worldC, int axis, float length, float radius,
	    const G3D::Color3& color)
	{
		const G3D::Matrix3& axisRotation = Math::getAxisRotationMatrix(axis);
		G3D::CoordinateFrame rotatedWorldC(worldC.rotation * axisRotation, worldC.translation);

		adorn->setObjectToWorldMatrix(rotatedWorldC);
		adorn->cylinderAlongX(radius, length, color, G3D::Color4::clear());
	}

	// Draws a highlighted border around one face of a box.
	void DrawAdorn::surfaceBorder(
	    Adorn* adorn, const G3D::Vector3& halfRealSize, float highlight, int surfaceId, const G3D::Color4& color)
	{
		int cX = surfaceId % 3;

		int polarity = (surfaceId < 3) ? 1 : -1;
		float direction = polarity * halfRealSize[cX];

		G3D::Vector3 p0;
		G3D::Vector3 p1;

		p0[cX] = direction - highlight;
		p1[cX] = direction + highlight;

		int cY = (cX + 1) % 3;
		int cZ = (cX + 2) % 3;

		for (int i = 0; i < 2; i++)
		{
			int c2 = i ? cY : cZ;
			int c3 = i ? cZ : cY;

			for (int polarity = -1; polarity <= 1; polarity += 2)
			{
				p0[c2] = polarity * halfRealSize[c2] - highlight;
				p1[c2] = polarity * halfRealSize[c2] + highlight;

				p0[c3] = -halfRealSize[c3] - highlight;
				p1[c3] = halfRealSize[c3] + highlight;

				adorn->box(G3D::AABox(p0, p1), color, G3D::Color4::clear());
			}
		}
	}
}

#include <OgreRoot.h>
#include <OgreRenderSystem.h>
#include <OgreHardwareBufferManager.h>
#include <OgreLogManager.h>
#include "OgreRbx/TwoDManager.h"
using namespace Ogre;

struct Batch
{
	ResourceHandle texture;
	RenderOperation::OperationType points;
	int mode;
	unsigned count;
};

// TwoDManager::Quad::mode for line lists; triangle lists use 0.
enum
{
	LineRectangle = 0,
	SingleLine = 1
};

// List iterator post-increment.
template <>
template <>
__declspec(noinline) std::list<Batch>::_Iterator<true> std::list<Batch>::_Iterator<true>::operator++(int)
{
	_Myt_iter result = *this;
	++*this;
	return result;
}

struct CmdIt : std::list<TwoDManager::Quad>::iterator
{
	__declspec(noinline) TwoDManager::Quad& get() const
	{
		return **this;
	}
};

struct BatchIt : std::list<Batch>::iterator
{
	__declspec(noinline) Batch& get() const
	{
		return **this;
	}
};

// Batches the queued 2D quads and draws them.
void TwoDManager::render()
{
	RenderSystem* rs = Root::getSingleton().getRenderSystem();
	std::list<TwoDManager::Quad>::iterator i, end;
	std::list<Batch> batches;
	if (quads.empty())
		return;
	end = quads.end();
	i = quads.begin();
	unsigned vertexCount = 0;
	for (; i != end; i++)
	{
		if (i->operationType == RenderOperation::OT_TRIANGLE_LIST)
			vertexCount += 6;
		else if (i->mode == LineRectangle)
			vertexCount += 8;
		else
			vertexCount += 2;
	}
	unsigned capacity = vertexCount;
	if (capacity < 120)
		capacity = 120;
	if (vertexBuffer.isNull() || vertexBuffer->getNumVertices() < capacity)
	{
		if (!vertexBuffer.isNull())
		{
			delete renderOp.vertexData;
			renderOp.vertexData = 0;
			vertexBuffer.setNull();
		}
		createVertexBuffer(capacity);
		if (vertexBuffer.isNull())
		{
			LogManager::getSingleton().logMessage("TwoDManager: failed to create hardware buffer\n", LML_NORMAL, false);
			return;
		}
	}
	float* buffer = static_cast<float*>(vertexBuffer->lock(HardwareBuffer::HBL_DISCARD));
	RGBA* colourOut;
	i = quads.begin();
	Batch batch;
	batch.texture = i->texture;
	batch.points = i->operationType;
	batch.mode = i->mode;
	batch.count = 0;
	while (i != end)
	{
		unsigned written;
		float* out = buffer;
		if (batch.points == RenderOperation::OT_TRIANGLE_LIST)
		{
			*out++ = i->left;
			*out++ = i->bottom;
			*out++ = -1.0f;
			colourOut = static_cast<RGBA*>(static_cast<void*>(out));
			*colourOut++ = i->colour;
			out = static_cast<float*>(static_cast<void*>(colourOut));
			*out++ = i->u0;
			*out++ = i->v1;
			*out++ = i->right;
			*out++ = i->top;
			*out++ = -1.0f;
			colourOut = static_cast<RGBA*>(static_cast<void*>(out));
			*colourOut++ = i->colour;
			out = static_cast<float*>(static_cast<void*>(colourOut));
			*out++ = i->u1;
			*out++ = i->v0;
			*out++ = i->left;
			*out++ = i->top;
			*out++ = -1.0f;
			colourOut = static_cast<RGBA*>(static_cast<void*>(out));
			*colourOut++ = i->colour;
			out = static_cast<float*>(static_cast<void*>(colourOut));
			*out++ = i->u0;
			*out++ = i->v0;
			*out++ = i->left;
			*out++ = i->bottom;
			*out++ = -1.0f;
			colourOut = static_cast<RGBA*>(static_cast<void*>(out));
			*colourOut++ = i->colour;
			out = static_cast<float*>(static_cast<void*>(colourOut));
			*out++ = i->u0;
			*out++ = i->v1;
			*out++ = i->right;
			*out++ = i->top;
			*out++ = -1.0f;
			colourOut = static_cast<RGBA*>(static_cast<void*>(out));
			*colourOut++ = i->colour;
			out = static_cast<float*>(static_cast<void*>(colourOut));
			*out++ = i->u1;
			*out++ = i->v0;
			*out++ = i->right;
			*out++ = i->bottom;
			*out++ = -1.0f;
			colourOut = static_cast<RGBA*>(static_cast<void*>(out));
			*colourOut++ = i->colour;
			out = static_cast<float*>(static_cast<void*>(colourOut));
			*out++ = i->u1;
			*out++ = i->v1;
			written = 6;
		}
		else
		{
			*out++ = i->left;
			*out++ = i->top;
			*out++ = -1.0f;
			colourOut = static_cast<RGBA*>(static_cast<void*>(out));
			*colourOut++ = i->colour;
			out = static_cast<float*>(static_cast<void*>(colourOut));
			*out++ = i->u0;
			*out = i->v0;
			if (batch.mode == LineRectangle)
			{
				out[1] = i->right;
				out += 2;
				*out++ = i->top;
				*out++ = -1.0f;
				colourOut = static_cast<RGBA*>(static_cast<void*>(out));
				*colourOut++ = i->colour;
				out = static_cast<float*>(static_cast<void*>(colourOut));
				*out++ = i->u0;
				*out++ = i->v0;
				*out++ = i->right;
				*out++ = i->top;
				*out++ = -1.0f;
				colourOut = static_cast<RGBA*>(static_cast<void*>(out));
				*colourOut++ = i->colour;
				out = static_cast<float*>(static_cast<void*>(colourOut));
				*out++ = i->u0;
				*out++ = i->v0;
				*out++ = i->right;
				*out++ = i->bottom;
				*out++ = -1.0f;
				colourOut = static_cast<RGBA*>(static_cast<void*>(out));
				*colourOut++ = i->colour;
				out = static_cast<float*>(static_cast<void*>(colourOut));
				*out++ = i->u0;
				*out++ = i->v0;
				*out++ = i->right;
				*out++ = i->bottom;
				*out++ = -1.0f;
				colourOut = static_cast<RGBA*>(static_cast<void*>(out));
				*colourOut++ = i->colour;
				out = static_cast<float*>(static_cast<void*>(colourOut));
				*out++ = i->u0;
				*out++ = i->v0;
				*out++ = i->left;
				*out++ = i->bottom;
				*out++ = -1.0f;
				colourOut = static_cast<RGBA*>(static_cast<void*>(out));
				*colourOut++ = i->colour;
				out = static_cast<float*>(static_cast<void*>(colourOut));
				*out++ = i->u0;
				*out++ = i->v0;
				*out++ = i->left;
				*out++ = i->bottom;
				*out++ = -1.0f;
				colourOut = static_cast<RGBA*>(static_cast<void*>(out));
				*colourOut++ = i->colour;
				out = static_cast<float*>(static_cast<void*>(colourOut));
				*out++ = i->u0;
				*out++ = i->v0;
				*out++ = static_cast<const CmdIt&>(i).get().left;
				*out++ = static_cast<const CmdIt&>(i).get().top;
				*out++ = -1.0f;
				colourOut = static_cast<RGBA*>(static_cast<void*>(out));
				*colourOut++ = static_cast<const CmdIt&>(i).get().colour;
				out = static_cast<float*>(static_cast<void*>(colourOut));
				*out++ = static_cast<const CmdIt&>(i).get().u0;
				*out++ = static_cast<const CmdIt&>(i).get().v0;
				written = 8;
			}
			else
			{
				out[1] = static_cast<const CmdIt&>(i).get().right;
				out += 2;
				*out++ = static_cast<const CmdIt&>(i).get().bottom;
				*out++ = -1.0f;
				colourOut = static_cast<RGBA*>(static_cast<void*>(out));
				*colourOut++ = static_cast<const CmdIt&>(i).get().colour;
				out = static_cast<float*>(static_cast<void*>(colourOut));
				*out++ = static_cast<const CmdIt&>(i).get().u0;
				*out++ = static_cast<const CmdIt&>(i).get().v0;
				written = 2;
			}
		}
		batch.count += written;
		buffer = out;
		i++;
		if (i == end || batch.texture != i->texture || batch.points != static_cast<const CmdIt&>(i).get().operationType)
		{
			batches.push_back(batch);
			if (i != end)
			{
				batch.texture = i->texture;
				batch.points = i->operationType;
				batch.mode = i->mode;
				batch.count = 0;
			}
		}
	}
	vertexBuffer->unlock();
	prepareRenderState();
	TexturePtr current;
	std::list<Batch>::iterator batchesEnd = batches.end();
	renderOp.vertexData->vertexStart = 0;
	TexturePtr previous;
	std::list<Batch>::iterator b;
	for (b = batches.begin(); b != batchesEnd; b++)
	{
		if (b->texture)
		{
			current = TextureManager::getSingleton().getByHandle(static_cast<const BatchIt&>(b).get().texture);
			if (current.get() != previous.get())
			{
				rs->_setTexture(0, true, current);
				rs->_setTextureMatrix(0, Matrix4::IDENTITY);
				LayerBlendModeEx colour, alpha;
				colour.blendType = LBT_COLOUR;
				if (current->getName() == "ft0" || current->getFormat() == PF_A8)
				{
					colour.source2 = LBS_DIFFUSE;
					colour.operation = LBX_SOURCE2;
				}
				else
				{
					colour.source2 = LBS_CURRENT;
					colour.operation = LBX_SOURCE1;
				}
				colour.source1 = LBS_TEXTURE;
				previous = current;
				alpha.blendType = LBT_ALPHA;
				alpha.source1 = LBS_TEXTURE;
				alpha.source2 = LBS_DIFFUSE;
				alpha.operation = LBX_SOURCE1;
				rs->_setTextureBlendMode(0, colour);
				rs->_setTextureBlendMode(0, alpha);
				rs->_setTextureUnitFiltering(0, FO_LINEAR, FO_LINEAR, FO_LINEAR);
			}
		}
		else
		{
			rs->_disableTextureUnit(0);
			previous.setNull();
		}
		renderOp.vertexData->vertexCount = b->count;
		renderOp.operationType = b->points;
		rs->_render(renderOp);
		renderOp.vertexData->vertexStart += b->count;
	}
	quads.clear();
}

namespace Ogre
{
	TwoDManager::TwoDManager() {}

	TwoDManager::~TwoDManager() {}

	// Binds the scene, target and render queue it draws into and starts listening.
	void TwoDManager::setup(SceneManager* sceneManager, RenderTarget* target, uint8 queueId, bool afterQueue, bool flag)
	{
		this->afterQueue = afterQueue;
		this->queueId = queueId;
		this->sceneManager = sceneManager;
		this->target = target;
		this->flag = flag;
		vertexBuffer.setNull();
		sceneManager->addRenderQueueListener(this);
	}

	// Queues a textured, coloured quad.
	void TwoDManager::addQuad(String textureName, const G3D::Color4& color, Real left, Real top, Real right,
	    Real bottom, Real u0, Real v0, Real u1, Real v1)
	{
		TexturePtr texture;

		Quad quad;
		quad.left = left;
		quad.top = top;
		quad.right = right;
		quad.bottom = bottom;
		quad.u0 = u0;
		quad.v0 = v0;
		quad.u1 = u1;
		quad.v1 = v1;

		RenderSystem* renderSystem = Root::getSingleton().getRenderSystem();
		renderSystem->convertColourValue(ColourValue(color.r, color.g, color.b, color.a), &quad.colour);
		quad.operationType = RenderOperation::OT_TRIANGLE_LIST;
		quad.mode = 0;

		if (textureName != "")
		{
			texture = TextureManager::getSingleton().getByName(textureName);
			if (texture.isNull())
				texture = TextureManager::getSingleton().load(textureName, "General");

			if (!texture.isNull())
			{
				quad.texture = texture.getPointer()->getHandle();
				if ((left == right) && (top == bottom))
				{
					texture.getPointer()->getWidth();
					texture.getPointer()->getHeight();
				}
			}
			else
				quad.texture = 0;
		}
		else
			quad.texture = 0;

		quads.push_back(quad);
	}

	// Queues an untextured shape of the given primitive type.
	void TwoDManager::primitive(RenderOperation::OperationType operationType, Real left, Real top, Real right,
	    Real bottom, const G3D::Color4& color)
	{
		Quad quad;
		quad.left = left;
		quad.top = top;
		quad.right = right;
		quad.bottom = bottom;
		RenderSystem* renderSystem = Root::getSingleton().getRenderSystem();
		renderSystem->convertColourValue(ColourValue(color.r, color.g, color.b, color.a), &quad.colour);
		quad.texture = 0;
		quad.operationType = operationType;
		quad.mode = 0;
		quads.push_back(quad);
	}

	// Queues a single line from (left, top) to (right, bottom), despite the name.
	void TwoDManager::outlineRectangle(Real left, Real top, Real right, Real bottom, const G3D::Color4& color)
	{
		Quad quad;
		quad.left = left;
		quad.top = top;
		quad.right = right;
		quad.bottom = bottom;
		RenderSystem* renderSystem = Root::getSingleton().getRenderSystem();
		renderSystem->convertColourValue(ColourValue(color.r, color.g, color.b, color.a), &quad.colour);
		quad.texture = 0;
		quad.operationType = RenderOperation::OT_LINE_LIST;
		quad.mode = SingleLine;
		quads.push_back(quad);
	}

	void TwoDManager::renderQueueStarted(uint8 queueGroupId, const String& invocation, bool& skipThisInvocation)
	{
		if (!afterQueue && queueGroupId == queueId)
			render();
	}

	void TwoDManager::renderQueueEnded(uint8 queueGroupId, const String& invocation, bool& repeatThisInvocation)
	{
		if (afterQueue && queueGroupId == queueId)
			render();
	}

	// INFERRED: createVertexBuffer and prepareRenderState names.
	void TwoDManager::prepareRenderState()
	{
		LayerBlendModeEx colour, alpha;
		RenderSystem* rs = Root::getSingleton().getRenderSystem();
		colour.blendType = LBT_COLOUR;
		colour.operation = LBX_SOURCE1;
		colour.source1 = LBS_TEXTURE;
		alpha.blendType = LBT_ALPHA;
		alpha.operation = LBX_SOURCE1;
		alpha.source1 = LBS_TEXTURE;
		TextureUnitState::UVWAddressingMode address = {
		    TextureUnitState::TAM_CLAMP, TextureUnitState::TAM_CLAMP, TextureUnitState::TAM_CLAMP};
		rs->_setWorldMatrix(Matrix4::IDENTITY);
		Matrix4 projection;
		if (flag)
		{
			Matrix4 view = Matrix4::IDENTITY;
			view[0][3] = -0.5f;
			view[1][3] = -0.5f;
			view[2][3] = 0;
			view[0][0] = 0.5f;
			view[1][1] = 0.5f;
			view[2][2] = 0;
			rs->_setViewMatrix(view);
			rs->_makeOrthoMatrix(Radian(Math::PI * 0.5f), static_cast<float>(target->getWidth()) / target->getHeight(),
			    1, 0, projection);
		}
		else
		{
			float nearPlane = target->getHeight() * 0.5f;
			target->getHeight();
			Matrix4 view = Matrix4::IDENTITY;
			view.setTrans(Vector3(target->getWidth() * -0.5f, target->getHeight() * -0.5f, 0));
			rs->_setViewMatrix(view);
			rs->_makeOrthoMatrix(Radian(Math::PI * 0.5f), static_cast<float>(target->getWidth()) / target->getHeight(),
			    nearPlane, 0, projection);
		}
		rs->_setProjectionMatrix(projection);
		rs->_setTextureMatrix(0, Matrix4::IDENTITY);
		rs->_setTextureCoordSet(0, 0);
		rs->_setTextureCoordCalculation(0, TEXCALC_NONE);
		rs->_setTextureUnitFiltering(0, FO_LINEAR, FO_LINEAR, FO_LINEAR);
		rs->_setTextureBlendMode(0, colour);
		rs->_setTextureBlendMode(0, alpha);
		rs->_setTextureAddressingMode(0, address);
		rs->_disableTextureUnitsFrom(1);
		rs->setLightingEnabled(false);
		rs->_setFog(FOG_NONE, ColourValue::White, 1, 0, 1);
		rs->_setCullingMode(CULL_NONE);
		rs->_setDepthBufferParams(false, false, CMPF_LESS_EQUAL);
		rs->_setColourBufferWriteEnabled(true, true, true, false);
		rs->setShadingType(SO_GOURAUD);
		rs->_setPolygonMode(PM_SOLID);
		rs->unbindGpuProgram(GPT_FRAGMENT_PROGRAM);
		rs->unbindGpuProgram(GPT_VERTEX_PROGRAM);
		rs->_setSceneBlending(SBF_SOURCE_ALPHA, SBF_ONE_MINUS_SOURCE_ALPHA);
		rs->_setAlphaRejectSettings(CMPF_ALWAYS_PASS, 0);
	}

	// INFERRED: method name, from TwoDManager::render.
	void TwoDManager::createVertexBuffer(unsigned int count)
	{
		renderOp.vertexData = new VertexData;
		renderOp.vertexData->vertexStart = 0;
		VertexDeclaration* declaration = renderOp.vertexData->vertexDeclaration;
		size_t offset = 0;
		declaration->addElement(0, offset, VET_FLOAT3, VES_POSITION);
		offset += VertexElement::getTypeSize(VET_FLOAT3);
		declaration->addElement(0, offset, VET_COLOUR, VES_DIFFUSE);
		offset += VertexElement::getTypeSize(VET_COLOUR);
		declaration->addElement(0, offset, VET_FLOAT2, VES_TEXTURE_COORDINATES);
		vertexBuffer = HardwareBufferManager::getSingleton().createVertexBuffer(
		    declaration->getVertexSize(0), count, HardwareBuffer::HBU_DYNAMIC_WRITE_ONLY_DISCARDABLE, false);
		renderOp.vertexData->vertexBufferBinding->setBinding(0, vertexBuffer);
		renderOp.useIndexes = false;
		renderOp.operationType = RenderOperation::OT_TRIANGLE_LIST;
	}
}

#include "OgreRbx/VRbxFont.h"
#include "OgreRbx/VisualEngine.h"
#include <OgreTextureManager.h>
#include "G3D/BinaryInput.h"
#include "G3D/fileutils.h"

namespace Ogre
{
	// INFERRED: counter spelling; original read/write address0097dbc8.
	int fontTextureCount = 0;

	// Reads glyph widths, metrics and the texture from a font file.
	RbxFont::RbxFont(const std::string& filename, G3D::BinaryInput& b)
	{
		b.readInt32(); // version

		// Read the widths
		for (int c = 0; c < 128; ++c)
		{
			subWidth[c] = b.readUInt16();
		}

		baseline = b.readUInt16();
		int texWidth = b.readUInt16();
		charWidth = texWidth / 16;
		charHeight = texWidth / 16;

		// The input may not be a power of 2
		int width = G3D::ceilPow2(charWidth * 16);
		int height = G3D::ceilPow2(charHeight * 8);

		const G3D::uint8* ptr = ((G3D::uint8*)b.getCArray()) + b.getPosition();

		char name[8];
		_snprintf(name, 8, "ft%d", fontTextureCount++);
		texture = TextureManager::getSingleton().create(name, "General");
		DataStreamPtr stream(new MemoryDataStream((void*)ptr, width * height, false));
		texture->loadRawData(stream, width, height, PF_A8);
	}

	// Builds the vertex and texture coordinate array for a string.
	G3D::Vector2 RbxFont::computePackedArray(
	    const std::string& s, double x, double y, double w, double h, Spacing spacing, G3D::Vector2* array) const
	{
		const double propW = w / charWidth;
		const size_t n = s.length(); // unsigned in the original (jbe/jb loop tests)

		// Shrink the vertical texture coordinates by 1 texel to avoid
		// bilinear interpolation interactions with mipmapping.
		float sy = h / charHeight;

		float x0 = 0;

		const float mwidth = subWidth[(int)'M'] * 0.85f * propW;

		int count = -1;
		for (size_t i = 0; i < n; ++i)
		{
			char c = s[i] & 127; // s[i] % 128; avoid using illegal chars

			if (c != ' ')
			{
				int row = c >> 4; // fast version of c / 16
				int col = c & 15; // fast version of c % 16

				// Fixed width
				float sx = (spacing == PROPORTIONAL_SPACING) ? (charWidth - subWidth[static_cast<int>(c)]) * propW * 0.5f : 0.0f;

				float xx = x - sx;
				// Tex, Vert
				++count;
				array[count].x = col * charWidth;
				array[count].y = row * charHeight + 1;

				++count;
				array[count].x = xx;
				array[count].y = y + sy;

				++count;
				array[count].x = col * charWidth;
				array[count].y = (row + 1) * charHeight - 2;

				++count;
				array[count].x = xx;
				array[count].y = y + h - sy;

				xx += w;
				++count;
				array[count].x = (col + 1) * charWidth - 1;
				array[count].y = (row + 1) * charHeight - 2;

				++count;
				array[count].x = xx;
				array[count].y = y + h - sy;

				++count;
				array[count].x = (col + 1) * charWidth - 1;
				array[count].y = row * charHeight + 1;

				++count;
				array[count].x = xx;
				array[count].y = y + sy;
			}

			x += (spacing == PROPORTIONAL_SPACING) ? propW * subWidth[static_cast<int>(c)] : mwidth;
		}

		return G3D::Vector2(x - x0, h);
	}

	// Returns the screen width and height of a string at the given size and spacing.
	// INFERRED: method spelling from GFont port; unique target00684640.
	G3D::Vector2 RbxFont::get2DStringBounds(const std::string& s, double size, Spacing spacing) const
	{
		int n = s.length();

		double h = size * 1.5;
		double w = h * charWidth / charHeight;
		double propW = w / charWidth;
		double x = 0;
		double y = h;

		if (spacing == PROPORTIONAL_SPACING)
		{
			for (int i = 0; i < n; ++i)
			{
				char c = s[i] & 127;
				x += propW * subWidth[static_cast<int>(c)];
			}
		}
		else
		{
			x = subWidth[(int)'M'] * n * 0.85 * propW;
		}

		return G3D::Vector2(x, y);
	}

	// G3D GFont::draw2D with the OpenGL vertex arrays replaced by one TwoDManager::addQuad per character
	// (outline passes at dx,dy = +-1 when outline.a > 0.05, then the color pass).
	G3D::Vector2 RbxFont::draw2D(VisualEngine* visualEngine, const std::string& s, const G3D::Vector2& pos2D,
	    double size, const G3D::Color4& color, const G3D::Color4& border, XAlign xalign, YAlign yalign,
	    Spacing spacing) const
	{
		float x = pos2D.x;
		float y = pos2D.y;

		float h = size * 1.5f;
		float w = h * charWidth / charHeight;

		switch (xalign)
		{
		case XALIGN_RIGHT:
			x -= get2DStringBounds(s, size, spacing).x;
			break;

		case XALIGN_CENTER:
			x -= get2DStringBounds(s, size, spacing).x / 2;
			break;

		default:
			break;
		}

		// Ogre's 2D space is y-up: Roblox's port shifts by h for YALIGN_TOP and leaves YALIGN_BOTTOM alone.
		switch (yalign)
		{
		case YALIGN_TOP:
			y -= h;
			break;

		case YALIGN_BASELINE:
			y -= baseline * h / static_cast<double>(charHeight);
			break;

		case YALIGN_CENTER:
			y -= h / 2.0;
			break;

		default:
			break;
		}

		int numChars = 0;
		for (unsigned int i = 0; i < s.length(); ++i)
		{
			numChars += ((s[i] % 128) != ' ') ? 1 : 0;
		}
		if (numChars == 0)
		{
			return G3D::Vector2(0, h);
		}

		// Packed vertex array; tex coord and vertex are interlaced, 4 vertices per character.
		G3D::Vector2* array = (G3D::Vector2*)malloc(numChars * 4 * 2 * sizeof(G3D::Vector2));

		G3D::Vector2 bounds;
		bounds = computePackedArray(s, x, y, w, h, spacing, array);

		TwoDManager* twoD = visualEngine->twoD;
		int texWidth = texture->getWidth();
		int texHeight = texture->getHeight();

		if (border.a > 0.05f)
		{
			for (int dy = -1; dy <= 1; dy += 2)
			{
				for (int dx = -1; dx <= 1; dx += 2)
				{
					if ((dx != 0) || (dy != 0))
					{
						const G3D::Vector2* q = array;
						for (int i = 0; i < numChars; ++i, q += 8)
						{
							twoD->addQuad(texture->getName(), border, q[1].x + dx, q[1].y + dy, q[5].x + dx,
							    q[5].y + dy, q[0].x / texWidth, q[4].y / texHeight, q[4].x / texWidth,
							    q[0].y / texHeight);
						}
					}
				}
			}
		}

		// Draw foreground
		for (int i = 0; i < numChars; ++i)
		{
			const G3D::Vector2* q = array + i * 8;
			twoD->addQuad(texture->getName(), color, q[1].x, q[1].y, q[5].x, q[5].y, q[0].x / texWidth,
			    q[4].y / texHeight, q[4].x / texWidth, q[0].y / texHeight);
		}

		free(array);

		return bounds;
	}

	// Loads a font from file, or returns null if it does not exist.
	SharedPtr<RbxFont> RbxFont::fromFile(const std::string& filename)
	{
		if (!G3D::fileExists(filename))
		{
			return SharedPtr<RbxFont>();
		}

		G3D::BinaryInput b(filename, G3D::G3D_LITTLE_ENDIAN, true);
		return SharedPtr<RbxFont>(new RbxFont(filename, b));
	}
}

#include "OgreRbx/RbxSubEntity.h"
#include "OgreRbx/RbxSceneNode.h"
#include "OgreRbx/RbxSubMesh.h"
#include <OgreEntity.h>
#include <OgreCamera.h>
#include <OgreLight.h>
#include <OgreEdgeListBuilder.h>

namespace Ogre
{
	// Sets up the render data for one shadow volume, with an optional separate light cap.
	RbxSubEntity::RbxSubEntityShadowRenderable::RbxSubEntityShadowRenderable(Entity* parent,
	    HardwareIndexBufferSharedPtr* indexBuffer, const VertexData* vertexData, bool createSeparateLightCap,
	    RbxSubEntity* subEntity, bool isLightCap)
	    : mSubEntity(subEntity)
	{
		mCurrentVertexData = vertexData;

		mRenderOp.indexData = new IndexData();
		mRenderOp.indexData->indexBuffer = *indexBuffer;
		mRenderOp.indexData->indexStart = 0;

		mRenderOp.vertexData = new VertexData();
		mRenderOp.vertexData->vertexDeclaration->addElement(0, 0, VET_FLOAT3, VES_POSITION);
		mOriginalPosBufferBinding = vertexData->vertexDeclaration->findElementBySemantic(VES_POSITION)->getSource();
		mPositionBuffer = vertexData->vertexBufferBinding->getBuffer(mOriginalPosBufferBinding);
		mRenderOp.vertexData->vertexBufferBinding->setBinding(0, mPositionBuffer);
		if (!vertexData->hardwareShadowVolWBuffer.isNull())
		{
			mRenderOp.vertexData->vertexDeclaration->addElement(1, 0, VET_FLOAT1, VES_TEXTURE_COORDINATES, 0);
			mWBuffer = vertexData->hardwareShadowVolWBuffer;
			mRenderOp.vertexData->vertexBufferBinding->setBinding(1, mWBuffer);
		}
		mRenderOp.vertexData->vertexStart = vertexData->vertexStart;

		if (isLightCap)
		{
			mRenderOp.vertexData->vertexCount = vertexData->vertexCount;
		}
		else
		{
			mRenderOp.vertexData->vertexCount = vertexData->vertexCount * 2;
			if (createSeparateLightCap)
			{
				mLightCap = new RbxSubEntityShadowRenderable(parent, indexBuffer, vertexData, false, subEntity, true);
			}
		}
	}

	// Frees the shadow renderable's index and vertex data.
	RbxSubEntity::RbxSubEntityShadowRenderable::~RbxSubEntityShadowRenderable()
	{
		delete mRenderOp.indexData;
		delete mRenderOp.vertexData;
		mRenderOp.indexData = 0;
		mRenderOp.vertexData = 0;
	}

	void RbxSubEntity::RbxSubEntityShadowRenderable::getWorldTransforms(Matrix4* xform) const
	{
		mSubEntity->getWorldTransforms(xform);
	}

	const Quaternion& RbxSubEntity::RbxSubEntityShadowRenderable::getWorldOrientation(void) const
	{
		return mSubEntity->getWorldOrientation();
	}

	const Vector3& RbxSubEntity::RbxSubEntityShadowRenderable::getWorldPosition(void) const
	{
		return mSubEntity->getWorldPosition();
	}

	HardwareVertexBufferSharedPtr RbxSubEntity::RbxSubEntityShadowRenderable::getPositionBuffer(void)
	{
		return mPositionBuffer;
	}

	bool RbxSubEntity::RbxSubEntityShadowRenderable::isVisible(void) const
	{
		return mSubEntity->isVisible();
	}

	RbxSubEntity::RbxSubEntity(Entity* parent) : SubEntity(parent, 0), mLod(0), mCastShadows(true)
	{
		mShadowSubMesh = 0;
		mLodSubMeshes[0] = 0;
	}

	// Stores the sub-mesh for the given level of detail.
	RbxSubEntity::RbxSubEntity(Entity* parent, SubMesh* subMesh, int lod)
	    : SubEntity(parent, 0),
	      mLod(lod),
	      mCastShadows(true)
	{
		mLodSubMeshes[0] = 0;
		if (lod == 0)
			mSubMesh = subMesh;
		else
			mLodSubMeshes[mLod - 1] = subMesh;
		mShadowSubMesh = 0;
	}

	// Deletes the shadow renderables.
	RbxSubEntity::~RbxSubEntity()
	{
		for (int i = 0; i < static_cast<int>(mShadowRenderables.size()); ++i)
		{
			delete mShadowRenderables[i];
		}
		mShadowRenderables.clear();
	}

	// Returns the draw data for the current level of detail.
	void RbxSubEntity::getRenderOperation(RenderOperation& op)
	{
		if (mLod == 0)
			mSubMesh->_getRenderOperation(op, 0);
		else
			mLodSubMeshes[mLod - 1]->_getRenderOperation(op, 0);
	}

	void RbxSubEntity::getWorldTransforms(Matrix4* xform) const
	{
		*xform = mTransform;
	}

	// Returns the orientation from the transform and logs a performance warning.
	const Quaternion& RbxSubEntity::getWorldOrientation(void) const
	{
		LogManager::getSingleton().logMessage("RBX perf warning!");
		static Quaternion orientation = mTransform.extractQuaternion();
		return orientation;
	}

	// Returns the squared distance to the camera, using the cached value when possible.
	Real RbxSubEntity::getSquaredViewDepth(const Camera* cam) const
	{
		if (mCachedCamera == cam)
			return mCachedCameraDist;
		dynamic_cast<RbxSceneNode*>(mParentEntity->getParentNode());
		Vector3 diff = mTransform.getTrans() - cam->getDerivedPosition();
		return diff.squaredLength();
	}

	void RbxSubEntity::setCustomValue(Real value)
	{
		mCustomValue = value;
	}

	Real RbxSubEntity::getCustomValue(void) const
	{
		return mCustomValue;
	}

	bool RbxSubEntity::getCastShadows(void) const
	{
		return mCastShadows;
	}

	EdgeData* RbxSubEntity::getEdgeList(void)
	{
		throw std::exception("RBX RbxSubEntity::getEdgeList(): should not be called");
	}

	bool RbxSubEntity::hasEdgeList(void)
	{
		throw std::exception("RBX RbxSubEntity::hasEdgeList(): should not be called");
	}

	const AxisAlignedBox& RbxSubEntity::getLightCapBounds(void) const
	{
		return getWorldBoundingBox();
	}

	// Returns the light cap bounds extruded away from the light.
	const AxisAlignedBox& RbxSubEntity::getDarkCapBounds(const Light& light, Real dirLightExtrusionDist) const
	{
		static AxisAlignedBox darkCapBounds;
		darkCapBounds = getLightCapBounds();
		extrudeBounds(darkCapBounds, light.getAs4DVector(), dirLightExtrusionDist);
		return darkCapBounds;
	}

	Real RbxSubEntity::getPointExtrusionDistance(const Light* l) const
	{
		return getExtrusionDistance(mTransform.getTrans(), l);
	}

	void RbxSubEntity::setMaterial(const MaterialPtr& material)
	{
		mpMaterial = material;
	}

	// Assigns the sub-mesh for one level of detail.
	void RbxSubEntity::setSubMesh(int lod, SubMesh* subMesh)
	{
		if (lod == 0)
			mSubMesh = subMesh;
		else
			mLodSubMeshes[lod - 1] = subMesh;
	}

	// Returns the sub-mesh for one level of detail.
	SubMesh* RbxSubEntity::getSubMesh(int lod)
	{
		if (lod == 0)
			return mSubMesh;
		return mLodSubMeshes[lod - 1];
	}

	void RbxSubEntity::setLod(int lod)
	{
		mLod = lod;
	}

	// Returns the lowest-detail sub-mesh available.
	SubMesh* RbxSubEntity::getCoarsestSubMesh(void)
	{
		SubMesh* subMesh = 0;
		for (int i = sizeof(mLodSubMeshes) / sizeof(mLodSubMeshes[0]) - 1; i >= 0; --i)
		{
			if (mLodSubMeshes[i])
			{
				subMesh = mLodSubMeshes[i];
				break;
			}
		}
		return subMesh ? subMesh : mSubMesh;
	}

	// Generates shadow volumes for a light from the mesh edge data.
	ShadowCaster::ShadowRenderableListIterator RbxSubEntity::getShadowVolumeRenderableIterator(
	    ShadowTechnique shadowTechnique, const Light* light, HardwareIndexBufferSharedPtr* indexBuffer, bool extrude,
	    Real extrusionDistance, unsigned long flags)
	{
		RbxSubMesh* mesh = static_cast<RbxSubMesh*>(mShadowSubMesh ? mShadowSubMesh : getCurrentSubMesh());
		mesh->prepareEdges();

		Vector4 lightPos = light->getAs4DVector();
		Matrix4 world2Obj = mTransform.inverseAffine();
		lightPos = world2Obj.transformAffine(lightPos);

		EdgeData* edgeList = mesh->edgeData;
		if (!edgeList)
			return ShadowRenderableListIterator(mShadowRenderables.begin(), mShadowRenderables.end());

		bool init = mShadowRenderables.empty();
		EdgeData::EdgeGroupList::iterator egi;
		ShadowRenderableList::iterator si, siend;
		RbxSubEntityShadowRenderable* esr = 0;
		if (init)
			mShadowRenderables.resize(edgeList->edgeGroups.size());

		siend = mShadowRenderables.end();
		egi = edgeList->edgeGroups.begin();
		for (si = mShadowRenderables.begin(); si != siend; ++si, ++egi)
		{
			const VertexData* vertexData = egi->vertexData;
			if (init)
				*si = new RbxSubEntityShadowRenderable(0, indexBuffer, vertexData, !extrude, this);

			esr = static_cast<RbxSubEntityShadowRenderable*>(*si);
			HardwareVertexBufferSharedPtr positionBuffer = esr->getPositionBuffer();
			if (extrude)
			{
				ShadowCaster::extrudeVertices(
				    positionBuffer, egi->vertexData->vertexCount, lightPos, extrusionDistance);
			}
			positionBuffer->suppressHardwareUpdate(false);
		}

		updateEdgeListLightFacing(edgeList, lightPos);
		generateShadowVolume(edgeList, *indexBuffer, light, mShadowRenderables, flags);
		return ShadowRenderableListIterator(mShadowRenderables.begin(), mShadowRenderables.end());
	}

	// Returns the sub-mesh used for shadows, falling back to the base mesh.
	SubMesh* RbxSubEntity::getCurrentSubMesh(void) const
	{
		SubMesh* subMesh = 0;
		for (int lod = 0; lod >= 0; --lod)
		{
			if (mLodSubMeshes[lod])
			{
				subMesh = mLodSubMeshes[lod];
				break;
			}
		}
		if (!subMesh)
			subMesh = mSubMesh;
		return subMesh;
	}

	// Returns a bounding box around the entity position sized from the mesh radius.
	const AxisAlignedBox& RbxSubEntity::getWorldBoundingBox(bool derive) const
	{
		static AxisAlignedBox box;
		RbxSubMesh* mesh = static_cast<RbxSubMesh*>(mShadowSubMesh ? mShadowSubMesh : getCurrentSubMesh());
		Vector3 position = mTransform.getTrans();
		Real radius = mesh->radius * 1.7f;
		box.setExtents(position + Vector3(-radius, -radius, -radius), position + Vector3(radius, radius, radius));
		return box;
	}

	void RbxSubEntity::setSubMesh(SubMesh* subMesh)
	{
		mSubMesh = subMesh;
	}
}

#pragma float_control(precise, on, push)

namespace Ogre
{
	RbxSubMesh::RbxSubMesh() : rbxFlag(false), edgeData(0), bounds() {}

	RbxSubMesh::~RbxSubMesh()
	{
		delete edgeData;
	}

	// Builds the edge list needed for stencil shadows, once.
	void RbxSubMesh::prepareEdges()
	{
		if (!rbxFlag)
		{
			vertexData->prepareForShadowVolume();
			rbxFlag = true;
			EdgeListBuilder builder;
			builder.addVertexData(vertexData);
			builder.addIndexData(indexData, 0, operationType);
			edgeData = builder.build();
		}
	}
}

#pragma float_control(pop)
