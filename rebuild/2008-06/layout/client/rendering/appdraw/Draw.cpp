// Draw.cpp
// Debug and editor drawing: G3D shapes, selection boxes, drag handles and joint markers.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast
#include "G3D/Box.h"
#include "G3D/Capsule.h"
#include "G3D/Cylinder.h"
#include "GLG3D/Draw.h"
#include "GLG3D/RenderDevice.h"
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast /I{headers}/variants/mfc-noinline-pcxstr /I{headers}/variants/std-noinline-string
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
				const float yaw0 = y * static_cast<float>(G3D_PI) / 13;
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
			// util/SurfaceType.h order (ROTATE, ROTATE_V, ROTATE_P).
			if (type >= 6 && type <= 8)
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

			G3D::Vector3 bleh = part.gridSize;
			spokes(bleh.z * 0.5, bleh.x, adorn);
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

		if (surfaceType == 7 || surfaceType == 8)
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
