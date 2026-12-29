// RbxAdornState.cpp
// Drawing state for adornments rendered through Ogre.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "OgreRbx/RbxAdornState.h"
#include <OgreManualObject.h>
#include <OgreSceneManager.h>
#include "ViewNew/RenderBaseMesh.h"

#include <G3D/Vector3.h>
#include <ddraw.h>
#include <OgreRoot.h>
#include <OgreStringConverter.h>
#include <OgreLogManager.h>
#include "OgreRbx/VisualEngine.h"
#include "OgreRbx/GeometryCreate.h"
#include <OgreMaterialManager.h>
#include <OgreMeshManager.h>
#include "OgreRbx/RbxSceneNode.h"
#include "OgreRbx/TwoDManager.h"
#include "OgreRbx/RbxSceneManager.h"
#include <OgreRenderWindow.h>
#include <OgreRenderSystem.h>
#include <d3d9.h>
#include <OgreHardwareBufferManager.h>
#include <OgreVertexIndexData.h>
#include <OgreVector3.h>
#include <G3D/Color4.h>
#include "OgreRbx/RbxSubMesh.h"
// INFERRED: analog 00679ae0 names receiver OgreUtil; target consumes position/normal triples and four-float colors.
namespace RBX {
class OgreUtil {
public:
    Ogre::VertexData* createVertexData(const Ogre::Vector3*, unsigned, const Ogre::Vector3*, const G3D::Color4*, const float*);
};
}
namespace Ogre
{
	// Size of the sine and cosine tables (CACHE_SIZE in GLU's quad.c).
	const int CACHE_SIZE = 240;

	// INFERRED name: sets the offset added to every vertex.
	void RbxAdornState::setOffset(const Vector3& value)
	{
		offset = value;
	}

	// Sets smooth filled outward shapes with no colour override or offset.
	RbxAdornState::RbxAdornState()
	{
		normals = Smooth;
		textureCoords = false;
		orientation = Outside;
		drawStyle = Fill;
		colour = ColourValue(-1.0f, -1.0f, -1.0f, -1.0f);
		offset = Vector3(0.0f, 0.0f, 0.0f);
	}

// quad.c's GL_QUAD_STRIP vertices as an indexed triangle list.
#define VTX(R, Z) \
	{ \
		int count = positions.size(); \
		if (positions.size() >= 2) \
		{ \
			if (count % 2) \
			{ \
				object->position(positions[count - 1]); \
				object->index(index++); \
				object->normal(normalsCache[count - 1]); \
				object->position(positions[count - 2]); \
				object->index(index++); \
				object->normal(normalsCache[count - 2]); \
\
				object->position(R * sinCache[i] + off.x, R * cosCache[i] + off.y, Z + off.z); \
				object->index(index++); \
				object->normal(currentNormal); \
				positions.push_back(Ogre::Vector3(R * sinCache[i] + off.x, R * cosCache[i] + off.y, Z + off.z)); \
				normalsCache.push_back(currentNormal); \
			} \
			else \
			{ \
				object->position(positions[count - 2]); \
				object->index(index++); \
				object->normal(normalsCache[count - 2]); \
				object->position(positions[count - 1]); \
				object->index(index++); \
				object->normal(normalsCache[count - 1]); \
\
				object->position(R * sinCache[i] + off.x, R * cosCache[i] + off.y, Z + off.z); \
				object->index(index++); \
				object->normal(currentNormal); \
				positions.push_back(Ogre::Vector3(R * sinCache[i] + off.x, R * cosCache[i] + off.y, Z + off.z)); \
				normalsCache.push_back(currentNormal); \
			} \
		} \
		else \
		{ \
			positions.push_back(Ogre::Vector3(R * sinCache[i] + off.x, R * cosCache[i] + off.y, Z + off.z)); \
			normalsCache.push_back(currentNormal); \
		} \
	}
	ManualObject* RbxAdornState::cylinder(SceneManager* manager, const String& name, ManualObject* object,
	    float baseRadius, float topRadius, float height, int slices, int stacks)
	{
		if (!object)
			object = manager->createManualObject(name);
		const Ogre::Vector3& off = offset;

		int i, j;
		float sinCache[CACHE_SIZE];
		float cosCache[CACHE_SIZE];
		float sinCache2[CACHE_SIZE];
		float cosCache2[CACHE_SIZE];
		float sinCache3[CACHE_SIZE];
		float cosCache3[CACHE_SIZE];
		float angle;
		float zLow, zHigh;
		float sintemp, costemp;
		float length;
		float deltaRadius;
		float zNormal;
		float xyNormalRatio;
		float radiusLow, radiusHigh;
		int needCache2, needCache3;

		if (slices >= CACHE_SIZE)
			slices = CACHE_SIZE - 1;

		if (slices < 2 || stacks < 1 || baseRadius < 0.0 || topRadius < 0.0 || height < 0.0)
		{
			return 0;
		}

		deltaRadius = baseRadius - topRadius;
		length = sqrt(deltaRadius * deltaRadius + height * height);
		if (length == 0.0)
		{
			return 0;
		}

		needCache2 = needCache3 = 0;
		if (normals == Smooth)
		{
			needCache2 = 1;
		}

		if (normals == Flat)
		{
			if (drawStyle != Point)
			{
				needCache3 = 1;
			}
			if (drawStyle == Line)
			{
				needCache2 = 1;
			}
		}

		zNormal = deltaRadius / length;
		xyNormalRatio = height / length;

		for (i = 0; i < slices; i++)
		{
			angle = 2 * Ogre::Math::PI * i / slices;
			if (needCache2)
			{
				if (orientation == Outside)
				{
					sinCache2[i] = xyNormalRatio * sin(angle);
					cosCache2[i] = xyNormalRatio * cos(angle);
				}
				else
				{
					sinCache2[i] = -xyNormalRatio * sin(angle);
					cosCache2[i] = -xyNormalRatio * cos(angle);
				}
			}
			sinCache[i] = sin(angle);
			cosCache[i] = cos(angle);
		}

		if (needCache3)
		{
			for (i = 0; i < slices; i++)
			{
				angle = 2 * Ogre::Math::PI * (i - 0.5) / slices;
				if (orientation == Outside)
				{
					sinCache3[i] = xyNormalRatio * sin(angle);
					cosCache3[i] = xyNormalRatio * cos(angle);
				}
				else
				{
					sinCache3[i] = -xyNormalRatio * sin(angle);
					cosCache3[i] = -xyNormalRatio * cos(angle);
				}
			}
		}

		sinCache[slices] = sinCache[0];
		cosCache[slices] = cosCache[0];
		if (needCache2)
		{
			sinCache2[slices] = sinCache2[0];
			cosCache2[slices] = cosCache2[0];
		}
		if (needCache3)
		{
			sinCache3[slices] = sinCache3[0];
			cosCache3[slices] = cosCache3[0];
		}

		switch (drawStyle)
		{
			case Fill:

				for (j = 0; j < stacks; j++)
				{
					zLow = j * height / stacks;
					zHigh = (j + 1) * height / stacks;
					radiusLow = baseRadius - deltaRadius * (static_cast<float>(j) / stacks);
					radiusHigh = baseRadius - deltaRadius * (static_cast<float>(j + 1) / stacks);

					std::vector<Ogre::Vector3> positions;
					int index = 0;
					std::vector<Ogre::Vector3> normalsCache;
					Ogre::Vector3 currentNormal;
					object->begin("", Ogre::RenderOperation::OT_TRIANGLE_LIST);
					if (colour.r >= 0.0f)
						object->colour(colour);
					for (i = 0; i <= slices; i++)
					{
						switch (normals)
						{
							case Flat:
								currentNormal = Ogre::Vector3(sinCache3[i], cosCache3[i], zNormal);
								break;
							case Smooth:
								currentNormal = Ogre::Vector3(sinCache2[i], cosCache2[i], zNormal);
								break;
							case None:
							default:
								break;
						}
						if (orientation == Outside)
						{
							if (textureCoords)
							{
								object->textureCoord(1 - static_cast<float>(i) / slices, static_cast<float>(j) / stacks);
							}
							VTX(radiusLow, zLow);
							if (textureCoords)
							{
								object->textureCoord(1 - static_cast<float>(i) / slices, static_cast<float>(j + 1) / stacks);
							}
							VTX(radiusHigh, zHigh);
						}
						else
						{
							if (textureCoords)
							{
								object->textureCoord(1 - static_cast<float>(i) / slices, static_cast<float>(j + 1) / stacks);
							}
							VTX(radiusHigh, zHigh);
							if (textureCoords)
							{
								object->textureCoord(1 - static_cast<float>(i) / slices, static_cast<float>(j) / stacks);
							}
							VTX(radiusLow, zLow);
						}
					}
					object->end();
				}
				break;
			case Point:
				object->begin("", Ogre::RenderOperation::OT_POINT_LIST);
				if (colour.r >= 0.0f)
					object->colour(colour);
				for (i = 0; i < slices; i++)
				{
					sintemp = sinCache[i];
					costemp = cosCache[i];
					for (j = 0; j <= stacks; j++)
					{
						zLow = j * height / stacks;
						radiusLow = baseRadius - deltaRadius * (static_cast<float>(j) / stacks);

						object->position(
						    radiusLow * sintemp + offset.x, radiusLow * costemp + offset.y, zLow + offset.z);
						switch (normals)
						{
							case Flat:
							case Smooth:
								object->normal(sinCache2[i], cosCache2[i], zNormal);
								break;
							case None:
							default:
								break;
						}
						if (textureCoords)
						{
							object->textureCoord(1 - static_cast<float>(i) / slices, static_cast<float>(j) / stacks);
						}
					}
				}
				object->end();
				break;
			case Line:
				for (j = 1; j < stacks; j++)
				{
					zLow = j * height / stacks;
					radiusLow = baseRadius - deltaRadius * (static_cast<float>(j) / stacks);

					object->begin("", Ogre::RenderOperation::OT_LINE_STRIP);
					if (colour.r >= 0.0f)
						object->colour(colour);
					for (i = 0; i <= slices; i++)
					{
						object->position(
						    radiusLow * sinCache[i] + offset.x, radiusLow * cosCache[i] + offset.y, zLow + offset.z);
						switch (normals)
						{
							case Flat:
								object->normal(sinCache3[i], cosCache3[i], zNormal);
								break;
							case Smooth:
								object->normal(sinCache2[i], cosCache2[i], zNormal);
								break;
							case None:
							default:
								break;
						}
						if (textureCoords)
						{
							object->textureCoord(1 - static_cast<float>(i) / slices, static_cast<float>(j) / stacks);
						}
					}
					object->end();
				}
				// Falls through: the line style also draws the silhouette.
			case Silhouette:
				for (j = 0; j <= stacks; j += stacks)
				{
					zLow = j * height / stacks;
					radiusLow = baseRadius - deltaRadius * (static_cast<float>(j) / stacks);

					object->begin("", Ogre::RenderOperation::OT_LINE_STRIP);
					if (colour.r >= 0.0f)
						object->colour(colour);
					for (i = 0; i <= slices; i++)
					{
						object->position(
						    radiusLow * sinCache[i] + offset.x, radiusLow * cosCache[i] + offset.y, zLow + offset.z);
						switch (normals)
						{
							case Flat:
								object->normal(sinCache3[i], cosCache3[i], zNormal);
								break;
							case Smooth:
								object->normal(sinCache2[i], cosCache2[i], zNormal);
								break;
							case None:
							default:
								break;
						}
						if (textureCoords)
						{
							object->textureCoord(1 - static_cast<float>(i) / slices, static_cast<float>(j) / stacks);
						}
					}
					object->end();
				}
				for (i = 0; i < slices; i++)
				{
					switch (normals)
					{
						case Flat:
						case Smooth:
							object->normal(sinCache2[i], cosCache2[i], 0.0);
							break;
						case None:
						default:
							break;
					}
					sintemp = sinCache[i];
					costemp = cosCache[i];
					object->begin("", Ogre::RenderOperation::OT_LINE_STRIP);
					if (colour.r >= 0.0f)
						object->colour(colour);
					for (j = 0; j <= stacks; j++)
					{
						object->position(
						    radiusLow * sintemp + offset.x, radiusLow * costemp + offset.y, zLow + offset.z);
						zLow = j * height / stacks;
						radiusLow = baseRadius - deltaRadius * (static_cast<float>(j) / stacks);

						if (textureCoords)
						{
							object->textureCoord(1 - static_cast<float>(i) / slices, static_cast<float>(j) / stacks);
						}
					}
					object->end();
				}
				break;
			default:
				break;
		}

		return object;
	}

	ManualObject* RbxAdornState::partialDisk(SceneManager* manager, const String& name, ManualObject* object,
	    float innerRadius, float outerRadius, int slices, int loops, float startAngle, float sweepAngle)
	{
		if (!object)
			object = manager->createManualObject(name);
		int index = 0;

		int i, j;
		float sinCache[CACHE_SIZE];
		float cosCache[CACHE_SIZE];
		double angle;
		float sintemp, costemp;
		float deltaRadius;
		float radiusLow, radiusHigh;
		float texLow = 0.0f, texHigh = 0.0f;
		float angleOffset;
		int slices2;
		int finish;

		if (slices >= CACHE_SIZE)
			slices = CACHE_SIZE - 1;
		if (slices < 2 || loops < 1 || outerRadius <= 0.0f || innerRadius < 0.0f || innerRadius > outerRadius)
		{
			return 0;
		}

		if (sweepAngle < -360.0f)
			sweepAngle = 360.0f;
		if (sweepAngle > 360.0f)
			sweepAngle = 360.0f;
		if (sweepAngle < 0)
		{
			startAngle += sweepAngle;
			sweepAngle = -sweepAngle;
		}

		if (sweepAngle == 360.0f)
		{
			slices2 = slices;
		}
		else
		{
			slices2 = slices + 1;
		}

		deltaRadius = outerRadius - innerRadius;

		angleOffset = startAngle / 180.0f * Ogre::Math::PI;
		for (i = 0; i <= slices; i++)
		{
			angle = angleOffset + double((Ogre::Math::PI * sweepAngle) / 180.0f) * i / slices;
			sinCache[i] = sin(angle);
			cosCache[i] = cos(angle);
		}

		if (sweepAngle == 360.0f)
		{
			sinCache[slices] = sinCache[0];
			cosCache[slices] = cosCache[0];
		}

		switch (drawStyle)
		{
			case Fill:
				if (innerRadius == 0.0f)
				{
					finish = loops - 1;

					object->begin("", Ogre::RenderOperation::OT_TRIANGLE_FAN);
					index = 0;
					if (colour.r >= 0.0f)
						object->colour(colour);
					object->position(0.0f + offset.x, 0.0f + offset.y, 0.0f + offset.z);
					object->index(index++);
					switch (normals)
					{
						case Flat:
						case Smooth:
							if (orientation == Outside)
							{
								object->normal(0.0f, 0.0f, 1.0);
							}
							else
							{
								object->normal(0.0f, 0.0f, -1.0);
							}
							break;
						default:
						case None:
							break;
					}

					if (textureCoords)
					{
						object->textureCoord(0.5f, 0.5f);
					}
					radiusLow = outerRadius - deltaRadius * (static_cast<float>(loops - 1) / loops);
					if (textureCoords)
					{
						texLow = radiusLow / outerRadius / 2;
					}

					if (orientation == Outside)
					{
						for (i = slices; i >= 0; i--)
						{
							object->position(radiusLow * sinCache[i] + offset.x, radiusLow * cosCache[i] + offset.y,
							    0.0f + offset.z);
							object->index(index++);
							if (textureCoords)
							{
								object->textureCoord(texLow * sinCache[i] + 0.5f, texLow * cosCache[i] + 0.5f);
							}
						}
					}
					else
					{
						for (i = 0; i <= slices; i++)
						{
							object->position(radiusLow * sinCache[i] + offset.x, radiusLow * cosCache[i] + offset.y,
							    0.0f + offset.z);
							object->index(index++);
							if (textureCoords)
							{
								object->textureCoord(texLow * sinCache[i] + 0.5f, texLow * cosCache[i] + 0.5f);
							}
						}
					}
					object->end();
				}
				else
				{
					finish = loops;
				}
				for (j = 0; j < finish; j++)
				{
					radiusLow = outerRadius - deltaRadius * (static_cast<float>(j) / loops);
					radiusHigh = outerRadius - deltaRadius * (static_cast<float>(j + 1) / loops);
					if (textureCoords)
					{
						texLow = radiusLow / outerRadius / 2;
						texHigh = radiusHigh / outerRadius / 2;
					}

					std::vector<Ogre::Vector3> positions;
					object->begin("", Ogre::RenderOperation::OT_TRIANGLE_LIST);
					index = 0;
					if (colour.r >= 0.0f)
						object->colour(colour);
					switch (normals)
					{
						case Flat:
						case Smooth:
							if (orientation == Outside)
							{
								object->normal(0.0f, 0.0f, 1.0);
							}
							else
							{
								object->normal(0.0f, 0.0f, -1.0);
							}
							break;
						default:
						case None:
							break;
					}

					for (i = 0; i <= slices; i++)
					{
						if (orientation == Outside)
						{
							if (textureCoords)
							{
								object->textureCoord(texLow * sinCache[i] + 0.5f, texLow * cosCache[i] + 0.5f);
							}
							{
								int count = positions.size();
								if (positions.size() >= 2)
								{
									if (count % 2)
									{
										object->position(positions[count - 1]);
										object->index(index++);
										object->position(positions[count - 2]);
										object->index(index++);
										object->position(radiusLow * sinCache[i] + offset.x,
										    radiusLow * cosCache[i] + offset.y, 0.0f + offset.z);
										object->index(index++);
										positions.push_back(
										    Ogre::Vector3(radiusLow * sinCache[i], radiusLow * cosCache[i], 0.0f));
									}
									else
									{
										object->position(positions[count - 2]);
										object->index(index++);
										object->position(positions[count - 1]);
										object->index(index++);
										object->position(radiusLow * sinCache[i] + offset.x,
										    radiusLow * cosCache[i] + offset.y, 0.0f + offset.z);
										object->index(index++);
										positions.push_back(
										    Ogre::Vector3(radiusLow * sinCache[i], radiusLow * cosCache[i], 0.0f));
									}
								}
								else
								{
									positions.push_back(
									    Ogre::Vector3(radiusLow * sinCache[i], radiusLow * cosCache[i], 0.0f));
								}
							}

							if (textureCoords)
							{
								object->textureCoord(texHigh * sinCache[i] + 0.5f, texHigh * cosCache[i] + 0.5f);
							}
							{
								int count = positions.size();
								if (positions.size() >= 2)
								{
									if (count % 2)
									{
										object->position(positions[count - 1]);
										object->index(index++);
										object->position(positions[count - 2]);
										object->index(index++);
										object->position(radiusHigh * sinCache[i] + offset.x,
										    radiusHigh * cosCache[i] + offset.y, 0.0f + offset.z);
										object->index(index++);
										positions.push_back(
										    Ogre::Vector3(radiusHigh * sinCache[i], radiusHigh * cosCache[i], 0.0f));
									}
									else
									{
										object->position(positions[count - 2]);
										object->index(index++);
										object->position(positions[count - 1]);
										object->index(index++);
										object->position(radiusHigh * sinCache[i] + offset.x,
										    radiusHigh * cosCache[i] + offset.y, 0.0f + offset.z);
										object->index(index++);
										positions.push_back(
										    Ogre::Vector3(radiusHigh * sinCache[i], radiusHigh * cosCache[i], 0.0f));
									}
								}
								else
								{
									positions.push_back(
									    Ogre::Vector3(radiusHigh * sinCache[i], radiusHigh * cosCache[i], 0.0f));
								}
							}
						}
						else
						{
							if (textureCoords)
							{
								object->textureCoord(texHigh * sinCache[i] + 0.5f, texHigh * cosCache[i] + 0.5f);
							}
							{
								int count = positions.size();
								if (positions.size() >= 2)
								{
									if (count % 2)
									{
										object->position(positions[count - 1]);
										object->index(index++);
										object->position(positions[count - 2]);
										object->index(index++);
										object->position(radiusHigh * sinCache[i] + offset.x,
										    radiusHigh * cosCache[i] + offset.y, 0.0f + offset.z);
										object->index(index++);
										positions.push_back(
										    Ogre::Vector3(radiusHigh * sinCache[i], radiusHigh * cosCache[i], 0.0f));
									}
									else
									{
										object->position(positions[count - 2]);
										object->index(index++);
										object->position(positions[count - 1]);
										object->index(index++);
										object->position(radiusHigh * sinCache[i] + offset.x,
										    radiusHigh * cosCache[i] + offset.y, 0.0f + offset.z);
										object->index(index++);
										positions.push_back(
										    Ogre::Vector3(radiusHigh * sinCache[i], radiusHigh * cosCache[i], 0.0f));
									}
								}
								else
								{
									positions.push_back(
									    Ogre::Vector3(radiusHigh * sinCache[i], radiusHigh * cosCache[i], 0.0f));
								}
							}

							if (textureCoords)
							{
								object->textureCoord(texLow * sinCache[i] + 0.5f, texLow * cosCache[i] + 0.5f);
							}
							{
								int count = positions.size();
								if (positions.size() >= 2)
								{
									if (count % 2)
									{
										object->position(positions[count - 1]);
										object->index(index++);
										object->position(positions[count - 2]);
										object->index(index++);
										object->position(radiusLow * sinCache[i] + offset.x,
										    radiusLow * cosCache[i] + offset.y, 0.0f + offset.z);
										object->index(index++);
										positions.push_back(
										    Ogre::Vector3(radiusLow * sinCache[i], radiusLow * cosCache[i], 0.0f));
									}
									else
									{
										object->position(positions[count - 2]);
										object->index(index++);
										object->position(positions[count - 1]);
										object->index(index++);
										object->position(radiusLow * sinCache[i] + offset.x,
										    radiusLow * cosCache[i] + offset.y, 0.0f + offset.z);
										object->index(index++);
										positions.push_back(
										    Ogre::Vector3(radiusLow * sinCache[i], radiusLow * cosCache[i], 0.0f));
									}
								}
								else
								{
									positions.push_back(
									    Ogre::Vector3(radiusLow * sinCache[i], radiusLow * cosCache[i], 0.0f));
								}
							}
						}
					}
					object->end();
				}
				break;
			case Point:
				object->begin("", Ogre::RenderOperation::OT_POINT_LIST);
				index = 0;
				if (colour.r >= 0.0f)
					object->colour(colour);
				switch (normals)
				{
					case Flat:
					case Smooth:
						if (orientation == Outside)
						{
							object->normal(0.0f, 0.0f, 1.0);
						}
						else
						{
							object->normal(0.0f, 0.0f, -1.0);
						}
						break;
					default:
					case None:
						break;
				}

				for (i = 0; i < slices2; i++)
				{
					sintemp = sinCache[i];
					costemp = cosCache[i];
					for (j = 0; j <= loops; j++)
					{
						radiusLow = outerRadius - deltaRadius * (static_cast<float>(j) / loops);

						object->position(
						    radiusLow * sintemp + offset.x, radiusLow * costemp + offset.y, 0.0f + offset.z);
						object->index(index++);
						if (textureCoords)
						{
							texLow = radiusLow / outerRadius / 2;

							object->textureCoord(texLow * sinCache[i] + 0.5f, texLow * cosCache[i] + 0.5f);
						}
					}
				}
				object->end();
				break;
			case Line:
				if (innerRadius == outerRadius)
				{
					object->begin("", Ogre::RenderOperation::OT_LINE_STRIP);
					index = 0;
					if (colour.r >= 0.0f)
						object->colour(colour);
					switch (normals)
					{
						case Flat:
						case Smooth:
							if (orientation == Outside)
							{
								object->normal(0.0f, 0.0f, 1.0);
							}
							else
							{
								object->normal(0.0f, 0.0f, -1.0);
							}
							break;
						default:
						case None:
							break;
					}

					for (i = 0; i <= slices; i++)
					{
						object->position(innerRadius * sinCache[i] + offset.x, innerRadius * cosCache[i] + offset.y,
						    0.0f + offset.z);
						object->index(index++);
						if (textureCoords)
						{
							object->textureCoord(sinCache[i] / 2 + 0.5f, cosCache[i] / 2 + 0.5f);
						}
					}
					object->end();
					break;
				}
				for (j = 0; j <= loops; j++)
				{
					radiusLow = outerRadius - deltaRadius * (static_cast<float>(j) / loops);
					if (textureCoords)
					{
						texLow = radiusLow / outerRadius / 2;
					}

					object->begin("", Ogre::RenderOperation::OT_LINE_STRIP);
					index = 0;
					if (colour.r >= 0.0f)
						object->colour(colour);

					for (i = 0; i <= slices; i++)
					{
						object->position(
						    radiusLow * sinCache[i] + offset.x, radiusLow * cosCache[i] + offset.y, 0.0f + offset.z);
						object->index(index++);
						if (textureCoords)
						{
							object->textureCoord(texLow * sinCache[i] + 0.5f, texLow * cosCache[i] + 0.5f);
						}
					}
					object->end();
				}
				for (i = 0; i < slices2; i++)
				{
					sintemp = sinCache[i];
					costemp = cosCache[i];
					object->begin("", Ogre::RenderOperation::OT_LINE_STRIP);
					index = 0;
					if (colour.r >= 0.0f)
						object->colour(colour);

					for (j = 0; j <= loops; j++)
					{
						radiusLow = outerRadius - deltaRadius * (static_cast<float>(j) / loops);

						object->position(
						    radiusLow * sintemp + offset.x, radiusLow * costemp + offset.y, 0.0f + offset.z);
						object->index(index++);
						if (textureCoords)
						{
							texLow = radiusLow / outerRadius / 2;
							object->textureCoord(texLow * sinCache[i] + 0.5f, texLow * cosCache[i] + 0.5f);
						}
					}
					object->end();
				}
				break;
			case Silhouette:
				if (sweepAngle < 360.0f)
				{
					for (i = 0; i <= slices; i += slices)
					{
						sintemp = sinCache[i];
						costemp = cosCache[i];
						object->begin("", Ogre::RenderOperation::OT_LINE_STRIP);
						index = 0;
						if (colour.r >= 0.0f)
							object->colour(colour);
						switch (normals)
						{
							case Flat:
							case Smooth:
								if (orientation == Outside)
								{
									object->normal(0.0f, 0.0f, 1.0);
								}
								else
								{
									object->normal(0.0f, 0.0f, -1.0);
								}
								break;
							default:
							case None:
								break;
						}

						for (j = 0; j <= loops; j++)
						{
							radiusLow = outerRadius - deltaRadius * (static_cast<float>(j) / loops);

							object->position(
							    radiusLow * sintemp + offset.x, radiusLow * costemp + offset.y, 0.0f + offset.z);
							object->index(index++);
							if (textureCoords)
							{
								texLow = radiusLow / outerRadius / 2;
								object->textureCoord(texLow * sinCache[i] + 0.5f, texLow * cosCache[i] + 0.5f);
							}
						}
						object->end();
					}
				}
				for (j = 0; j <= loops; j += loops)
				{
					radiusLow = outerRadius - deltaRadius * (static_cast<float>(j) / loops);
					if (textureCoords)
					{
						texLow = radiusLow / outerRadius / 2;
					}

					object->begin("", Ogre::RenderOperation::OT_LINE_STRIP);
					index = 0;
					if (colour.r >= 0.0f)
						object->colour(colour);

					for (i = 0; i <= slices; i++)
					{
						object->position(
						    radiusLow * sinCache[i] + offset.x, radiusLow * cosCache[i] + offset.y, 0.0f + offset.z);
						object->index(index++);
						if (textureCoords)
						{
							object->textureCoord(texLow * sinCache[i] + 0.5f, texLow * cosCache[i] + 0.5f);
						}
					}
					object->end();
					if (innerRadius == outerRadius)
						break;
				}
				break;
			default:
				break;
		}

		return object;
	}

	ManualObject* RbxAdornState::disk(SceneManager* manager, const String& name, ManualObject* object,
	    float innerRadius, float outerRadius, int slices, int loops)
	{
		return partialDisk(manager, name, object, innerRadius, outerRadius, slices, loops, 0.0f, 360.0f);
	}

	ManualObject* RbxAdornState::sphere(
	    SceneManager* manager, const String& name, ManualObject* object, float radius, int slices, int stacks)
	{
		const Ogre::Vector3& off = offset;
		if (!object)
			object = manager->createManualObject(name);
		unsigned int index = 0;

		int i, j;
		float sinCache1a[CACHE_SIZE];
		float cosCache1a[CACHE_SIZE];
		float sinCache2a[CACHE_SIZE];
		float cosCache2a[CACHE_SIZE];
		float sinCache3a[CACHE_SIZE];
		float cosCache3a[CACHE_SIZE];
		float sinCache1b[CACHE_SIZE];
		float cosCache1b[CACHE_SIZE];
		float sinCache2b[CACHE_SIZE];
		float cosCache2b[CACHE_SIZE];
		float sinCache3b[CACHE_SIZE];
		float cosCache3b[CACHE_SIZE];
		float angle;
		float zLow, zHigh;
		float sintemp1, sintemp2, sintemp3 = 0.0, sintemp4 = 0.0;
		float costemp1, costemp2 = 0.0, costemp3 = 0.0, costemp4 = 0.0;
		bool needCache2, needCache3;
		int start, finish;

		if (slices >= CACHE_SIZE)
			slices = CACHE_SIZE - 1;
		if (stacks >= CACHE_SIZE)
			stacks = CACHE_SIZE - 1;
		if (slices < 2 || stacks < 1 || radius < 0.0)
		{
			return 0;
		}

		needCache2 = needCache3 = false;

		if (normals == Smooth)
		{
			needCache2 = true;
		}

		if (normals == Flat)
		{
			if (drawStyle != Point)
			{
				needCache3 = true;
			}
			if (drawStyle == Line)
			{
				needCache2 = true;
			}
		}

		for (i = 0; i < slices; i++)
		{
			angle = 2 * Ogre::Math::PI * i / slices;
			sinCache1a[i] = sin(angle);
			cosCache1a[i] = cos(angle);
			if (needCache2)
			{
				sinCache2a[i] = sinCache1a[i];
				cosCache2a[i] = cosCache1a[i];
			}
		}

		for (j = 0; j <= stacks; j++)
		{
			angle = Ogre::Math::PI * j / stacks;
			if (needCache2)
			{
				if (orientation == Outside)
				{
					sinCache2b[j] = sin(angle);
					cosCache2b[j] = cos(angle);
				}
				else
				{
					sinCache2b[j] = -sin(angle);
					cosCache2b[j] = -cos(angle);
				}
			}
			sinCache1b[j] = radius * sin(angle);
			cosCache1b[j] = radius * cos(angle);
		}

		sinCache1b[0] = 0;
		sinCache1b[stacks] = 0;

		if (needCache3)
		{
			for (i = 0; i < slices; i++)
			{
				angle = 2 * Ogre::Math::PI * (i - 0.5) / slices;
				sinCache3a[i] = sin(angle);
				cosCache3a[i] = cos(angle);
			}
			for (j = 0; j <= stacks; j++)
			{
				angle = Ogre::Math::PI * (j - 0.5) / stacks;
				if (orientation == Outside)
				{
					sinCache3b[j] = sin(angle);
					cosCache3b[j] = cos(angle);
				}
				else
				{
					sinCache3b[j] = -sin(angle);
					cosCache3b[j] = -cos(angle);
				}
			}
		}

		sinCache1a[slices] = sinCache1a[0];
		cosCache1a[slices] = cosCache1a[0];
		if (needCache2)
		{
			sinCache2a[slices] = sinCache2a[0];
			cosCache2a[slices] = cosCache2a[0];
		}
		if (needCache3)
		{
			sinCache3a[slices] = sinCache3a[0];
			cosCache3a[slices] = cosCache3a[0];
		}

		switch (drawStyle)
		{
			case Fill:
				if (!textureCoords)
				{
					start = 1;
					finish = stacks - 1;
					object->begin("", Ogre::RenderOperation::OT_TRIANGLE_FAN);
					if (colour.r >= 0.0f)
						object->colour(colour);
					index = 0;
					object->position(0.0 + off.x, 0.0 + off.y, radius + off.z);
					object->index(index++);
					switch (normals)
					{
						case Flat:
							sintemp3 = sinCache3b[1];
							costemp3 = cosCache3b[1];
							break;
						case Smooth:
							sintemp3 = sinCache2b[1];
							costemp3 = cosCache2b[1];
							object->normal(sinCache2a[0] * sinCache2b[0], cosCache2a[0] * sinCache2b[0], cosCache2b[0]);
							break;
						default:
							break;
					}
					sintemp2 = sinCache1b[1];
					zHigh = cosCache1b[1];

					if (orientation == Outside)
					{
						for (i = slices; i >= 0; i--)
						{
							object->position(
							    sintemp2 * sinCache1a[i] + off.x, sintemp2 * cosCache1a[i] + off.y, zHigh + off.z);
							object->index(index++);
							switch (normals)
							{
								case Smooth:
									object->normal(sinCache2a[i] * sintemp3, cosCache2a[i] * sintemp3, costemp3);
									break;
								case Flat:
									if (i != slices)
									{
										object->normal(
										    sinCache3a[i + 1] * sintemp3, cosCache3a[i + 1] * sintemp3, costemp3);
									}
									break;
								case None:
								default:
									break;
							}
						}
					}
					else
					{
						for (i = 0; i <= slices; i++)
						{
							object->position(
							    sintemp2 * sinCache1a[i] + off.x, sintemp2 * cosCache1a[i] + off.y, zHigh + off.z);
							object->index(index++);
							switch (normals)
							{
								case Smooth:
									object->normal(sinCache2a[i] * sintemp3, cosCache2a[i] * sintemp3, costemp3);
									break;
								case Flat:
									object->normal(sinCache3a[i] * sintemp3, cosCache3a[i] * sintemp3, costemp3);
									break;
								case None:
								default:
									break;
							}
						}
					}
					object->end();

					object->begin("", Ogre::RenderOperation::OT_TRIANGLE_FAN);
					if (colour.r >= 0.0f)
						object->colour(colour);
					index = 0;
					object->position(0.0 + off.x, 0.0 + off.y, -radius + off.z);
					object->index(index++);

					if (orientation == Outside)
					{
						sintemp2 = sinCache1b[stacks - 1];
						zHigh = cosCache1b[stacks - 1];
						switch (normals)
						{
							case Flat:
								sintemp3 = sinCache3b[stacks];
								costemp3 = cosCache3b[stacks];
								break;
							case Smooth:
								sintemp3 = sinCache2b[stacks - 1];
								costemp3 = cosCache2b[stacks - 1];
								object->normal(sinCache2a[stacks] * sinCache2b[stacks],
								    cosCache2a[stacks] * sinCache2b[stacks], cosCache2b[stacks]);
								break;
							default:
								break;
						}
						for (i = 0; i <= slices; i++)
						{
							object->position(
							    sintemp2 * sinCache1a[i] + off.x, sintemp2 * cosCache1a[i] + off.y, zHigh + off.z);
							object->index(index++);
							switch (normals)
							{
								case Smooth:
									object->normal(sinCache2a[i] * sintemp3, cosCache2a[i] * sintemp3, costemp3);
									break;
								case Flat:
									object->normal(sinCache3a[i] * sintemp3, cosCache3a[i] * sintemp3, costemp3);
									break;
								case None:
								default:
									break;
							}
						}
					}
					else
					{
						for (i = slices; i >= 0; i--)
						{
							object->position(sinCache1b[1] * sinCache1a[i] + off.x,
							    sinCache1b[1] * cosCache1a[i] + off.y, cosCache1b[1] + off.z);
							object->index(index++);
							switch (normals)
							{
								case Smooth:
									object->normal(sinCache2a[i] * sintemp3, cosCache2a[i] * sintemp3, costemp3);
									break;
								case Flat:
									if (i != slices)
									{
										object->normal(
										    sinCache3a[i + 1] * sintemp3, cosCache3a[i + 1] * sintemp3, costemp3);
									}
									break;
								case None:
								default:
									break;
							}
						}
					}
					object->end();
				}
				else
				{
					start = 0;
					finish = stacks;
				}
				for (j = start; j < finish; j++)
				{
					zLow = cosCache1b[j];
					zHigh = cosCache1b[j + 1];
					sintemp1 = sinCache1b[j];
					sintemp2 = sinCache1b[j + 1];
					switch (normals)
					{
						case Flat:
							sintemp4 = sinCache3b[j + 1];
							costemp4 = cosCache3b[j + 1];
							break;
						case Smooth:
							if (orientation == Outside)
							{
								sintemp3 = sinCache2b[j + 1];
								costemp3 = cosCache2b[j + 1];
								sintemp4 = sinCache2b[j];
								costemp4 = cosCache2b[j];
							}
							else
							{
								sintemp3 = sinCache2b[j];
								costemp3 = cosCache2b[j];
								sintemp4 = sinCache2b[j + 1];
								costemp4 = cosCache2b[j + 1];
							}
							break;
						default:
							break;
					}

					std::vector<Ogre::Vector3> positions;
					std::vector<Ogre::Vector3> normalsCache;
					Ogre::Vector3 currentNormal;
					if (j == start)
					{
						object->begin("", Ogre::RenderOperation::OT_TRIANGLE_LIST);
						index = 0;
					}
					if (colour.r >= 0.0f)
						object->colour(colour);
					for (i = 0; i <= slices; i++)
					{
						switch (normals)
						{
							case Smooth:
								currentNormal =
								    Ogre::Vector3(sinCache2a[i] * sintemp3, cosCache2a[i] * sintemp3, costemp3);
								break;
							case Flat:
							case None:
							default:
								break;
						}
						if (orientation == Outside)
						{
							if (textureCoords)
							{
								object->textureCoord(1 - static_cast<float>(i) / slices, 1 - static_cast<float>(j + 1) / stacks);
							}
							{
								int count = positions.size();
								if (positions.size() >= 2)
								{
									if (count % 2)
									{
										object->position(positions[count - 1]);
										object->index(index++);
										object->normal(normalsCache[count - 1]);
										object->position(positions[count - 2]);
										object->index(index++);
										object->normal(normalsCache[count - 2]);
										object->position(sintemp2 * sinCache1a[i] + off.x,
										    sintemp2 * cosCache1a[i] + off.y, zHigh + off.z);
										object->index(index++);
										object->normal(currentNormal);
										positions.push_back(Ogre::Vector3(sintemp2 * sinCache1a[i] + off.x,
										    sintemp2 * cosCache1a[i] + off.y, zHigh + off.z));
										normalsCache.push_back(currentNormal);
									}
									else
									{
										object->position(positions[count - 2]);
										object->index(index++);
										object->normal(normalsCache[count - 2]);
										object->position(positions[count - 1]);
										object->index(index++);
										object->normal(normalsCache[count - 1]);
										object->position(sintemp2 * sinCache1a[i] + off.x,
										    sintemp2 * cosCache1a[i] + off.y, zHigh + off.z);
										object->index(index++);
										object->normal(currentNormal);
										positions.push_back(Ogre::Vector3(sintemp2 * sinCache1a[i] + off.x,
										    sintemp2 * cosCache1a[i] + off.y, zHigh + off.z));
										normalsCache.push_back(currentNormal);
									}
								}
								else
								{
									positions.push_back(Ogre::Vector3(sintemp2 * sinCache1a[i] + off.x,
									    sintemp2 * cosCache1a[i] + off.y, zHigh + off.z));
									normalsCache.push_back(currentNormal);
								}
							}
						}
						else
						{
							if (textureCoords)
							{
								object->textureCoord(1 - static_cast<float>(i) / slices, 1 - static_cast<float>(j) / stacks);
							}
							{
								int count = positions.size();
								if (positions.size() >= 2)
								{
									if (count % 2)
									{
										object->position(positions[count - 1]);
										object->index(index++);
										object->normal(normalsCache[count - 1]);
										object->position(positions[count - 2]);
										object->index(index++);
										object->normal(normalsCache[count - 2]);
										object->position(sintemp1 * sinCache1a[i] + off.x,
										    sintemp1 * cosCache1a[i] + off.y, zLow + off.z);
										object->index(index++);
										object->normal(currentNormal);
										positions.push_back(Ogre::Vector3(sintemp1 * sinCache1a[i] + off.x,
										    sintemp1 * cosCache1a[i] + off.y, zLow + off.z));
										normalsCache.push_back(currentNormal);
									}
									else
									{
										object->position(positions[count - 2]);
										object->index(index++);
										object->normal(normalsCache[count - 2]);
										object->position(positions[count - 1]);
										object->index(index++);
										object->normal(normalsCache[count - 1]);
										object->position(sintemp1 * sinCache1a[i] + off.x,
										    sintemp1 * cosCache1a[i] + off.y, zLow + off.z);
										object->index(index++);
										object->normal(currentNormal);
										positions.push_back(Ogre::Vector3(sintemp1 * sinCache1a[i] + off.x,
										    sintemp1 * cosCache1a[i] + off.y, zLow + off.z));
										normalsCache.push_back(currentNormal);
									}
								}
								else
								{
									positions.push_back(Ogre::Vector3(sintemp1 * sinCache1a[i] + off.x,
									    sintemp1 * cosCache1a[i] + off.y, zLow + off.z));
									normalsCache.push_back(currentNormal);
								}
							}
						}
						switch (normals)
						{
							case Smooth:
								currentNormal =
								    Ogre::Vector3(sinCache2a[i] * sintemp4, cosCache2a[i] * sintemp4, costemp4);
								break;
							case Flat:
								currentNormal =
								    Ogre::Vector3(sinCache3a[i] * sintemp4, cosCache3a[i] * sintemp4, costemp4);
								break;
							case None:
							default:
								break;
						}
						if (orientation == Outside)
						{
							if (textureCoords)
							{
								object->textureCoord(1 - static_cast<float>(i) / slices, 1 - static_cast<float>(j) / stacks);
							}
							{
								int count = positions.size();
								if (positions.size() >= 2)
								{
									if (count % 2)
									{
										object->position(positions[count - 1]);
										object->index(index++);
										object->normal(normalsCache[count - 1]);
										object->position(positions[count - 2]);
										object->index(index++);
										object->normal(normalsCache[count - 2]);
										object->position(sintemp1 * sinCache1a[i] + off.x,
										    sintemp1 * cosCache1a[i] + off.y, zLow + off.z);
										object->index(index++);
										object->normal(currentNormal);
										positions.push_back(Ogre::Vector3(sintemp1 * sinCache1a[i] + off.x,
										    sintemp1 * cosCache1a[i] + off.y, zLow + off.z));
										normalsCache.push_back(currentNormal);
									}
									else
									{
										object->position(positions[count - 2]);
										object->index(index++);
										object->normal(normalsCache[count - 2]);
										object->position(positions[count - 1]);
										object->index(index++);
										object->normal(normalsCache[count - 1]);
										object->position(sintemp1 * sinCache1a[i] + off.x,
										    sintemp1 * cosCache1a[i] + off.y, zLow + off.z);
										object->index(index++);
										object->normal(currentNormal);
										positions.push_back(Ogre::Vector3(sintemp1 * sinCache1a[i] + off.x,
										    sintemp1 * cosCache1a[i] + off.y, zLow + off.z));
										normalsCache.push_back(currentNormal);
									}
								}
								else
								{
									positions.push_back(Ogre::Vector3(sintemp1 * sinCache1a[i] + off.x,
									    sintemp1 * cosCache1a[i] + off.y, zLow + off.z));
									normalsCache.push_back(currentNormal);
								}
							}
						}
						else
						{
							if (textureCoords)
							{
								object->textureCoord(1 - static_cast<float>(i) / slices, 1 - static_cast<float>(j + 1) / stacks);
							}
							{
								int count = positions.size();
								if (positions.size() >= 2)
								{
									if (count % 2)
									{
										object->position(positions[count - 1]);
										object->index(index++);
										object->normal(normalsCache[count - 1]);
										object->position(positions[count - 2]);
										object->index(index++);
										object->normal(normalsCache[count - 2]);
										object->position(sintemp2 * sinCache1a[i] + off.x,
										    sintemp2 * cosCache1a[i] + off.y, zHigh + off.z);
										object->index(index++);
										object->normal(currentNormal);
										positions.push_back(Ogre::Vector3(sintemp2 * sinCache1a[i] + off.x,
										    sintemp2 * cosCache1a[i] + off.y, zHigh + off.z));
										normalsCache.push_back(currentNormal);
									}
									else
									{
										object->position(positions[count - 2]);
										object->index(index++);
										object->normal(normalsCache[count - 2]);
										object->position(positions[count - 1]);
										object->index(index++);
										object->normal(normalsCache[count - 1]);
										object->position(sintemp2 * sinCache1a[i] + off.x,
										    sintemp2 * cosCache1a[i] + off.y, zHigh + off.z);
										object->index(index++);
										object->normal(currentNormal);
										positions.push_back(Ogre::Vector3(sintemp2 * sinCache1a[i] + off.x,
										    sintemp2 * cosCache1a[i] + off.y, zHigh + off.z));
										normalsCache.push_back(currentNormal);
									}
								}
								else
								{
									positions.push_back(Ogre::Vector3(sintemp2 * sinCache1a[i] + off.x,
									    sintemp2 * cosCache1a[i] + off.y, zHigh + off.z));
									normalsCache.push_back(currentNormal);
								}
							}
						}
					}
					if (j == finish - 1)
						object->end();
				}
				break;
			case Point:
				object->begin("", Ogre::RenderOperation::OT_POINT_LIST);
				index = 0;
				if (colour.r >= 0.0f)
					object->colour(colour);
				for (j = 0; j <= stacks; j++)
				{
					sintemp1 = sinCache1b[j];
					costemp1 = cosCache1b[j];
					switch (normals)
					{
						case Flat:
						case Smooth:
							sintemp2 = sinCache2b[j];
							costemp2 = cosCache2b[j];
							break;
						default:
							break;
					}
					for (i = 0; i < slices; i++)
					{
						object->position(
						    sintemp1 * sinCache1a[i] + off.x, sintemp1 * cosCache1a[i] + off.y, costemp1 + off.z);
						object->index(index++);
						switch (normals)
						{
							case Flat:
							case Smooth:
								object->normal(sinCache2a[i] * sintemp2, cosCache2a[i] * sintemp2, costemp2);
								break;
							case None:
							default:
								break;
						}

						zLow = j * radius / stacks;

						if (textureCoords)
						{
							object->textureCoord(1 - static_cast<float>(i) / slices, 1 - static_cast<float>(j) / stacks);
						}
					}
				}
				object->end();
				break;
			case Line:
			case Silhouette:
				for (j = 1; j < stacks; j++)
				{
					sintemp1 = sinCache1b[j];
					costemp1 = cosCache1b[j];
					switch (normals)
					{
						case Flat:
						case Smooth:
							sintemp2 = sinCache2b[j];
							costemp2 = cosCache2b[j];
							break;
						default:
							break;
					}

					object->begin("", Ogre::RenderOperation::OT_LINE_STRIP);
					index = 0;
					if (colour.r >= 0.0f)
						object->colour(colour);
					for (i = 0; i <= slices; i++)
					{
						object->position(
						    sintemp1 * sinCache1a[i] + off.x, sintemp1 * cosCache1a[i] + off.y, costemp1 + off.z);
						object->index(index++);
						switch (normals)
						{
							case Flat:
								object->normal(sinCache3a[i] * sintemp2, cosCache3a[i] * sintemp2, costemp2);
								break;
							case Smooth:
								object->normal(sinCache2a[i] * sintemp2, cosCache2a[i] * sintemp2, costemp2);
								break;
							case None:
							default:
								break;
						}
						if (textureCoords)
						{
							object->textureCoord(1 - static_cast<float>(i) / slices, 1 - static_cast<float>(j) / stacks);
						}
					}
					object->end();
				}
				for (i = 0; i < slices; i++)
				{
					sintemp1 = sinCache1a[i];
					costemp1 = cosCache1a[i];
					switch (normals)
					{
						case Flat:
						case Smooth:
							sintemp2 = sinCache2a[i];
							costemp2 = cosCache2a[i];
							break;
						default:
							break;
					}

					object->begin("", Ogre::RenderOperation::OT_LINE_STRIP);
					index = 0;
					if (colour.r >= 0.0f)
						object->colour(colour);
					for (j = 0; j <= stacks; j++)
					{
						object->position(
						    sintemp1 * sinCache1b[j] + off.x, costemp1 * sinCache1b[j] + off.y, cosCache1b[j] + off.z);
						object->index(index++);
						switch (normals)
						{
							case Flat:
								object->normal(sintemp2 * sinCache3b[j], costemp2 * sinCache3b[j], cosCache3b[j]);
								break;
							case Smooth:
								object->normal(sintemp2 * sinCache2b[j], costemp2 * sinCache2b[j], cosCache2b[j]);
								break;
							case None:
							default:
								break;
						}

						if (textureCoords)
						{
							object->textureCoord(1 - static_cast<float>(i) / slices, 1 - static_cast<float>(j) / stacks);
						}
					}
					object->end();
				}
				break;
			default:
				break;
		}

		return object;
	}

// Ogre::VisualEngine: Roblox's owner of the Ogre Root, scene manager, camera and render window.
// INFERRED: +0x1c (4 bytes of the frame history) is never read or written; size 0x808 requires it.

	Root* sRoot;
	static DWORD sVideoMemory;
	static bool sVideoMemoryQueried;

	// Queries video memory through DirectDraw once and returns the cached value.
	DWORD getVideoMemory()
	{
		if (!sVideoMemoryQueried)
		{
			CoInitialize(0);
			LPDIRECTDRAW2 directDraw = 0;
			DWORD freeMemory = 0;
			if (SUCCEEDED(CoCreateInstance(CLSID_DirectDraw, 0, CLSCTX_INPROC_SERVER, IID_IDirectDraw2,
			        reinterpret_cast<void**>(&directDraw))))
			{
				directDraw->Initialize(0);
				DDSCAPS caps;
				caps.dwCaps = DDSCAPS_VIDEOMEMORY | DDSCAPS_LOCALVIDMEM;
				if (FAILED(directDraw->GetAvailableVidMem(&caps, &sVideoMemory, &freeMemory)))
				{
					sVideoMemory = 0;
					freeMemory = 0;
				}
				directDraw->Release();
			}
			CoUninitialize();
			sVideoMemoryQueried = true;
		}
		return sVideoMemory;
	}

	void destroyRoot()
	{
		if (sRoot)
		{
			delete sRoot;
			sRoot = 0;
		}
	}

	// Unloads resources that nothing else references, keeping names that match the patterns.
	void releaseUnusedResources(ResourceManager& manager, const String& type, const StringVector& keepPatterns)
	{
		StringVector names;
		ResourceManager::ResourceMapIterator it = manager.getResourceIterator();
		while (it.hasMoreElements())
		{
			ResourcePtr resource = it.getNext();
			const String& name = resource->getName();
			if (resource.useCount() == ResourceGroupManager::RESOURCE_SYSTEM_NUM_REFERENCE_COUNTS + 1 &&
			    resource->getGroup() != ResourceGroupManager::INTERNAL_RESOURCE_GROUP_NAME)
			{
				for (int i = 0; i < static_cast<int>(keepPatterns.size()); ++i)
				{
					if (StringUtil::match(name, keepPatterns[i], true))
						goto nextResource;
				}
				names.push_back(name);
			}
			else if (resource.useCount() <= ResourceGroupManager::RESOURCE_SYSTEM_NUM_REFERENCE_COUNTS)
			{
				LogManager::getSingleton().logMessage(
				    "Strange rc: " + StringConverter::toString(resource.useCount()) + "for " + name);
			}
		nextResource:;
		}
		for (int i = 0; i < static_cast<int>(names.size()); ++i)
		{
			ResourcePtr resource = manager.getByName(names[i]);
			manager.remove(resource);
			if (resource.useCount() != 1)
				LogManager::getSingleton().logMessage(String("Wrong ref count ") +
				    StringConverter::toString(resource.useCount()) + " for " + type + " " + resource->getName());
			else
				LogManager::getSingleton().logMessage(String("delete: ") + type + " " + resource->getName());
		}
	}

	// Logs every resource in a manager with its reference count and group.
	void dumpResources(ResourceManager& manager, const String& type)
	{
		ResourceManager::ResourceMapIterator it = manager.getResourceIterator();
		int index = 0;
		while (it.hasMoreElements())
		{
			ResourcePtr resource = it.getNext();
			LogManager::getSingleton().logMessage(type + StringConverter::toString(index) +
			    "(rc=" + StringConverter::toString(resource.useCount()) + ") " + resource->getName() +
			    " grp=" + resource->getGroup());
			++index;
		}
	}

	FrameHistory::FrameHistory() : count(0) {}

	void FrameHistory::push(const Frame& frame)
	{
		frames[count % 100] = frame;
		++count;
	}

	// Returns the frame recorded the given number of frames ago.
	FrameHistory::Frame* FrameHistory::get(int ago)
	{
		int index = count - ago - 1;
		return &frames[index % 100];
	}

	// Frames recorded so far.
	int FrameHistory::getCount() const
	{
		return count;
	}

	// Returns the median of the last n frame times, or -1 if there are too few.
	float FrameHistory::median(int n)
	{
		if (n > 99 || count < n)
			return -1.0f;
		std::vector<float> values(n);
		values.clear();
		for (int i = 1; i <= n; ++i)
			values.push_back(frames[(count - i) % 100].time);
		std::sort(values.begin(), values.end());
		return values[n / 2];
	}

	VisualEngine::VisualEngine()
	    : sceneManager(0), camera(0), renderTarget(0), viewport(0), twoD(0), largeVertexBufferSetting(-1)
	{
	}

	// Tears down the scene and render target and releases unused Ogre resources.
	VisualEngine::~VisualEngine()
	{
		if (!sRoot)
			return;
		if (sceneManager)
			sRoot->destroySceneManager(sceneManager);
		if (renderTarget)
			sRoot->detachRenderTarget(renderTarget);
		delete twoD;

		StringVector textureKeep;
		StringVector materialKeep;
		StringVector meshKeep;
		releaseUnusedResources(MaterialManager::getSingleton(), "Material", materialKeep);
		releaseUnusedResources(TextureManager::getSingleton(), "Texture", textureKeep);
		releaseUnusedResources(MeshManager::getSingleton(), "Mesh", materialKeep);
		dumpResources(MaterialManager::getSingleton(), "matl");
		dumpResources(TextureManager::getSingleton(), "tex");
		dumpResources(MeshManager::getSingleton(), "mesh");

		boost::call_once(&initializeGeometryContext, geometryOnce);
		std::map<RbxSubMesh*, String>& names = geometryContext->names;
		LogManager::getSingleton().logMessage("RBX sms c=" + StringConverter::toString(names.size()));
		if (!names.empty())
		{
			String remaining;
			for (std::map<RbxSubMesh*, String>::const_iterator it = names.begin(); it != names.end(); ++it)
				remaining += " " + it->second;
			LogManager::getSingleton().logMessage("RBX sms remaining: " + remaining);
		}

		MeshPtr mesh(MeshManager::getSingleton().getByName("rbxvb"));
		if (!mesh.isNull())
		{
			int total = mesh->getNumSubMeshes();
			int used = 0;
			for (int i = 0; i < total; ++i)
				if (mesh->getSubMesh(i)->indexData)
					++used;
			LogManager::getSingleton().logMessage("RBX sm c=" + StringConverter::toString(used));
		}
		if (RbxSceneNode::spheres)
			LogManager::getSingleton().logMessage(
			    "RBX sm2sph c=" + StringConverter::toString(RbxSceneNode::spheres->size()));
	}

	// Values of initialize's api argument.
	enum
	{
		ApiDirect3D9 = 0,
		ApiOpenGL = 1
	};

	// Creates the Ogre root, render system, window, scene manager and resources.
	void VisualEngine::initialize(int api, HWND hwnd, int width, int height, int antialiasMode, std::string logFile)
	{
		try
		{
			if (!sRoot)
			{
				sRoot = new Root("", "", logFile);
				static RbxSceneManagerFactory factory;
				sRoot->addSceneManagerFactory(&factory);
				ResourceGroupManager::getSingleton().initialiseResourceGroup("General");
				ResourceGroupManager::getSingleton().addResourceLocation(".", "FileSystem", "General");
				if (api == ApiDirect3D9)
				{
					try
					{
						sRoot->loadPlugin("rgdx.dll");
					}
					catch (std::exception& e)
					{
						LogManager::getSingleton().logMessage("Error loading DX9 render system.\n");
						destroyRoot();
						throw std::runtime_error(
						    std::string("Cannot initialize graphics; installation error likely. Error: ") + e.what());
					}
				}
				else if (api == ApiOpenGL)
				{
					try
					{
						sRoot->loadPlugin("rggl.dll");
					}
					catch (...)
					{
						LogManager::getSingleton().logMessage("Error loading OGL render system.\n");
						destroyRoot();
						throw std::runtime_error("Cannot initialize graphics; installation error likely.");
					}
				}
				try
				{
					sRoot->loadPlugin("rgpar.dll");
				}
				catch (...)
				{
					LogManager::getSingleton().logMessage("Error loading particle system.\n");
					destroyRoot();
					throw std::runtime_error("Cannot initialize gfx component; installation error likely.");
				}
				RenderSystemList* renderers = sRoot->getAvailableRenderers();
				sRoot->setRenderSystem(*renderers->begin());
				ConfigOptionMap& config = Root::getSingleton().getRenderSystem()->getConfigOptions();
				ConfigOptionMap::iterator precision = config.find("Floating-point mode");
				if (precision != config.end() && precision->second.currentValue != "Consistent")
				{
					precision->second.currentValue = "Consistent";
					LogManager::getSingleton().logMessage("NOTE forcing Floating-point mode to be Consistent");
				}
				sRoot->initialise(false);
			}

			videoMemorySize = getVideoMemory();
			ConfigOptionMap& options = Root::getSingleton().getRenderSystem()->getConfigOptions();

			static int windowCount = 0;
			char name[8];
			_snprintf(name, 8, "win%d", windowCount++);

			NameValuePairList params;
			params["externalWindowHandle"] = StringConverter::toString((unsigned long)hwnd);

			bool found = false;
			ConfigOptionMap::iterator videoMode = options.find("Video Mode");
			if (videoMode != options.end())
			{
				ConfigOption& option = videoMode->second;
				for (int i = 0; i < static_cast<int>(option.possibleValues.size()); ++i)
					if (StringUtil::match(option.possibleValues[i], "*32-bit*", false))
					{
						found = true;
						break;
					}
			}
			if (!found)
			{
				params["colourDepth"] = 16;
				LogManager::getSingleton().logMessage("RBX warning 16-bit color");
			}

			// antialiasMode and antialiasing use CRenderSettings::AntialiasingMode: 0 auto, 1 on, 2 off.
			if (antialiasMode == 0 || antialiasMode == 1)
			{
				ConfigOptionMap::iterator aa = options.find("Anti aliasing");
				int best = -1;
				if (aa != options.end())
				{
					StringVector& values = aa->second.possibleValues;
					for (int i = 0; i < static_cast<int>(values.size()); ++i)
					{
						if (values[i] == "NonMaskable 1")
						{
							if (best < 1)
								best = 1;
						}
						else if (values[i] == "NonMaskable 2")
						{
							if (best < 2)
								best = 2;
						}
						else if (values[i] == "NonMaskable 3")
						{
							if (best < 3)
								best = 3;
						}
						else if (values[i] == "NonMaskable 4")
						{
							if (best < 4)
								best = 4;
						}
					}
				}
				if (best >= 4)
				{
					params["FSAA"] = "1";
					params["FSAAQuality"] = "0";
					LogManager::getSingleton().logMessage("RBX antiliasing is on\n");
					antialiasing = 1;
				}
				else
				{
					LogManager::getSingleton().logMessage("RBX antiliasing is off\n");
					antialiasing = 2;
				}
			}
			else if (antialiasMode == 2)
			{
				antialiasing = 2;
			}

			try
			{
				renderTarget = sRoot->createRenderWindow(name, width, height, false, &params);
			}
			catch (...)
			{
				LogManager::getSingleton().logMessage("Error createRenderWindow.\n");
				throw std::runtime_error("Cannot open window.");
			}

			if (api == ApiDirect3D9)
			{
				try
				{
					IDirect3DSurface9* surface;
					renderTarget->getCustomAttribute("D3DZBUFFER", &surface);
					D3DSURFACE_DESC desc;
					if (SUCCEEDED(surface->GetDesc(&desc)))
					{
						switch (desc.Format)
						{
							case D3DFMT_D16_LOCKABLE:
							case D3DFMT_D16:
								zBufferBits = 16;
								break;
							case D3DFMT_D15S1:
								zBufferBits = 15;
								break;
							case D3DFMT_D32:
							case D3DFMT_D32F_LOCKABLE:
								zBufferBits = 32;
								break;
							case D3DFMT_D24S8:
							case D3DFMT_D24X8:
							case D3DFMT_D24X4S4:
							case D3DFMT_D24FS8:
								zBufferBits = 24;
								break;
							default:
								zBufferBits = 32;
								LogManager::getSingleton().logMessage("RBX unknown zbuffer format");
								break;
						}
					}
					else
					{
						zBufferBits = 24;
					}
				}
				catch (...)
				{
					zBufferBits = 24;
				}
			}
			else
			{
				zBufferBits = -1;
			}
			LogManager::getSingleton().logMessage("RBX zbuffer bits " + StringConverter::toString(zBufferBits));

			unsigned int maxVertexIndex = (unsigned int)-1;
			softwareVertexProcessing = false;
			textureSquareOnly = false;
			supportDepthBias = true;
			if (api == ApiDirect3D9)
			{
				try
				{
					IDirect3DDevice9* device;
					renderTarget->getCustomAttribute("D3DDEVICE", &device);
					D3DCAPS9 caps;
					device->GetDeviceCaps(&caps);
					maxVertexIndex = caps.MaxVertexIndex;
					LogManager::getSingleton().logMessage(
					    "RBX maxVertexIndex=" + StringConverter::toString(maxVertexIndex));
					softwareVertexProcessing = device->GetSoftwareVertexProcessing() != 0;
					LogManager::getSingleton().logMessage(
					    "RBX softwareVertexProcessing=" + StringConverter::toString(softwareVertexProcessing));
					bool& squareOnly = textureSquareOnly;
					squareOnly = (static_cast<BYTE>(caps.TextureCaps) & D3DPTEXTURECAPS_SQUAREONLY) != 0;
					LogManager::getSingleton().logMessage(
					    "RBX textureSquareOnly=" + StringConverter::toString(textureSquareOnly));
					bool& depthBias = supportDepthBias;
					depthBias = (caps.RasterCaps & D3DPRASTERCAPS_DEPTHBIAS) != 0;
					LogManager::getSingleton().logMessage(
					    "RBX supportDepthBias=" + StringConverter::toString(supportDepthBias));
				}
				catch (...)
				{
				}
			}

			ConfigOptionMap::const_iterator renderingDevice = options.find("Rendering Device");
			String deviceName;
			if (renderingDevice != options.end())
				deviceName = renderingDevice->second.currentValue;
			else
				deviceName = "Unknown";
			LogManager::getSingleton().logMessage("RBX device=" + deviceName);
			LogManager::getSingleton().logMessage("RBX vidMemSize=" + StringConverter::toString(videoMemorySize));

			bool smallBuffers = maxVertexIndex < 0x10000 || StringUtil::match(deviceName, "*Intel*", false) ||
			    StringUtil::match(deviceName, "*GeForce*MX*", false) || videoMemorySize / (1024 * 1024) < 32;
			if (smallBuffers)
			{
				LogManager::getSingleton().logMessage("RBX useLargeVertexBuffer=false");
				useLargeVertexBufferAdorn = false;
				useLargeVertexBuffer = false;
			}
			else
			{
				LogManager::getSingleton().logMessage("RBX useLargeVertexBuffer=true");
				useLargeVertexBufferAdorn = true;
				useLargeVertexBuffer = true;
			}
			if (largeVertexBufferSetting == 0)
			{
				useLargeVertexBufferAdorn = false;
				useLargeVertexBuffer = false;
			}
			else if (largeVertexBufferSetting == 1)
			{
				useLargeVertexBufferAdorn = true;
				useLargeVertexBuffer = true;
			}

			if (StringUtil::match(deviceName, "*Savage*") && !textureSquareOnly)
			{
				LogManager::getSingleton().logMessage("RBX Savage lies");
				textureSquareOnly = true;
			}

			static int sceneCount = 0;
			String sceneName = String("sm") + StringConverter::toString(sceneCount++);
			sceneManager = dynamic_cast<RbxSceneManager*>(sRoot->createSceneManager("RbxSceneManager", sceneName));
			camera = sceneManager->createCamera("Camera");
			camera->setAutoAspectRatio(true);
			camera->setNearClipDistance(5.0f);
			viewport = renderTarget->addViewport(camera);
			viewport->setBackgroundColour(ColourValue(0, 0, 0));
			camera->setAspectRatio(Real(width) / height);
			ResourceGroupManager::getSingleton().initialiseAllResourceGroups();
			if (videoMemorySize > 0)
				TextureManager::getSingleton().setMemoryBudget(videoMemorySize);
			twoD = new TwoDManager();
			twoD->setup(sceneManager, renderTarget, RENDER_QUEUE_OVERLAY, true, false);
		}
		catch (Ogre::Exception& e)
		{
			throw std::runtime_error(e.getDescription().c_str());
		}
	}

	Vector3 toVector3(const G3D::Vector3& vector)
	{
		return Vector3(vector.x, vector.y, vector.z);
	}

	ColourValue toColourValue(const G3D::Color4& colour)
	{
		return ColourValue(colour.r, colour.g, colour.b, colour.a);
	}

	// Creates a submesh with a 16 or 32 bit static index buffer.
	SubMesh* GeometryBuilder::createIndices(
	    const MeshPtr& mesh, const unsigned short* indices16, const unsigned* indices32, unsigned triangles)
	{
		boost::call_once(initializeGeometryContext, geometryOnce);
		boost::recursive_mutex::scoped_lock lock(geometryContext->mutex);
		SubMesh* submesh = mesh->createSubMesh();
		size_t count = triangles * 3;
		HardwareIndexBufferSharedPtr buffer = HardwareBufferManager::getSingleton().createIndexBuffer(
		    indices16 ? HardwareIndexBuffer::IT_16BIT : HardwareIndexBuffer::IT_32BIT, count,
		    HardwareBuffer::HBU_STATIC_WRITE_ONLY);
		buffer->writeData(0, buffer->getSizeInBytes(),
		    indices16 ? static_cast<const void*>(indices16) : static_cast<const void*>(indices32), true);
		submesh->useSharedVertices = true;
		submesh->indexData->indexBuffer = buffer;
		submesh->indexData->indexCount = count;
		submesh->indexData->indexStart = 0;
		return submesh;
	}
}

namespace RBX
{
	// Builds Ogre vertex buffers from position, normal, colour and texture coordinate arrays.
	// INFERRED: receiver and signature (00679ae0).
	Ogre::VertexData* OgreUtil::createVertexData(const Ogre::Vector3* positions, unsigned int count,
	    const Ogre::Vector3* normals, const G3D::Color4* colors, const float* texCoords)
	{
		Ogre::RenderSystem* rs = Ogre::Root::getSingleton().getRenderSystem();
		Ogre::VertexData* vd = new Ogre::VertexData();
		vd->vertexCount = count;
		Ogre::VertexDeclaration* decl = vd->vertexDeclaration;
		unsigned short source = 0;
		decl->addElement(source, 0, Ogre::VET_FLOAT3, Ogre::VES_POSITION);
		unsigned int vsize = Ogre::VertexElement::getTypeSize(Ogre::VET_FLOAT3);
		Ogre::HardwareVertexBufferSharedPtr vbuf = Ogre::HardwareBufferManager::getSingleton().createVertexBuffer(
		    vsize, vd->vertexCount, Ogre::HardwareBuffer::HBU_STATIC_WRITE_ONLY);
		vbuf->writeData(0, vbuf->getSizeInBytes(), positions, true);
		Ogre::VertexBufferBinding* bind = vd->vertexBufferBinding;
		bind->setBinding(source, vbuf);
		++source;
		if (colors)
		{
			std::vector<Ogre::uint32> colourData;
			colourData.resize(count);
			for (unsigned int i = 0; i < count; ++i)
			{
				float ca = colors[i].r;
				float cb = colors[i].r;
				float cg = colors[i].r;
				float cr = colors[i].r;
				Ogre::ColourValue c(cr, cg, cb, ca);
				rs->convertColourValue(c, &colourData[i]);
			}
			decl->addElement(source, 0, Ogre::VET_COLOUR, Ogre::VES_DIFFUSE);
			unsigned int csize = Ogre::VertexElement::getTypeSize(Ogre::VET_COLOUR);
			vbuf = Ogre::HardwareBufferManager::getSingleton().createVertexBuffer(
			    csize, vd->vertexCount, Ogre::HardwareBuffer::HBU_STATIC_WRITE_ONLY);
			vbuf->writeData(0, vbuf->getSizeInBytes(), &colourData[0], true);
			bind->setBinding(source, vbuf);
			++source;
		}
		if (normals)
		{
			decl->addElement(source, 0, Ogre::VET_FLOAT3, Ogre::VES_NORMAL);
			unsigned int size = Ogre::VertexElement::getTypeSize(Ogre::VET_FLOAT3);
			vbuf = Ogre::HardwareBufferManager::getSingleton().createVertexBuffer(
			    size, vd->vertexCount, Ogre::HardwareBuffer::HBU_STATIC_WRITE_ONLY);
			vbuf->writeData(0, vbuf->getSizeInBytes(), normals, true);
			bind->setBinding(source, vbuf);
			++source;
		}
		if (texCoords)
		{
			decl->addElement(source, 0, Ogre::VET_FLOAT2, Ogre::VES_TEXTURE_COORDINATES);
			unsigned int size = Ogre::VertexElement::getTypeSize(Ogre::VET_FLOAT2);
			vbuf = Ogre::HardwareBufferManager::getSingleton().createVertexBuffer(
			    size, vd->vertexCount, Ogre::HardwareBuffer::HBU_STATIC_WRITE_ONLY);
			vbuf->writeData(0, vbuf->getSizeInBytes(), texCoords, true);
			bind->setBinding(source, vbuf);
		}
		return vd;
	}
}

namespace Ogre
{
	// Replaces a mesh's shared vertex data and sets its bounds.
	// INFERRED method name; 00679e70 replaces Mesh::sharedVertexData (+0x1e4),
	void GeometryBuilder::update(MeshPtr& mesh, const float* vertices, unsigned vertexCount, const float* normals,
	    const float* colours, const float* texCoords, const Vector3* minimum, const Vector3* maximum)
	{
		if (mesh->sharedVertexData)
		{
			delete mesh->sharedVertexData;
			mesh->sharedVertexData = 0;
		}
		mesh->sharedVertexData = createVertexData(vertices, vertexCount, normals, colours, texCoords);
		Vector3 difference;
		if (minimum && maximum)
		{
			mesh->_setBounds(
			    AxisAlignedBox(minimum->x, minimum->y, minimum->z, maximum->x, maximum->y, maximum->z), true);
			difference.z = maximum->z - minimum->z;
			difference.y = maximum->y - minimum->y;
			difference.x = maximum->x - minimum->x;
			mesh->_setBoundingSphereRadius(
			    static_cast<float>(sqrt(static_cast<double>(difference.squaredLength()))) * 0.5f);
		}
		else
		{
			Vector3 low(1.0e9f, 1.0e9f, 1.0e9f), high(-1.0e9f, -1.0e9f, -1.0e9f);
			for (unsigned i = 0; i < 3 * vertexCount; i += 3)
			{
				if (low.x > vertices[i])
					low.x = vertices[i];
				if (low.y > vertices[i + 1])
					low.y = vertices[i + 1];
				if (low.z > vertices[i + 2])
					low.z = vertices[i + 2];
				if (high.x < vertices[i])
					high.x = vertices[i];
				if (high.y < vertices[i + 1])
					high.y = vertices[i + 1];
				if (high.z < vertices[i + 2])
					high.z = vertices[i + 2];
			}
			mesh->_setBounds(AxisAlignedBox(low.x, low.y, low.z, high.x, high.y, high.z), true);
			difference.z = high.z - low.z;
			difference.y = high.y - low.y;
			difference.x = high.x - low.x;
			mesh->_setBoundingSphereRadius(
			    static_cast<float>(sqrt(static_cast<double>(difference.squaredLength()))) * 0.5f);
		}
	}

// INFERRED: 0067c130 inlines box construction but imports Vector3::length (unlike 0067bcc0).

	// Creates an indexed submesh with its own vertex and index buffers.
	// INFERRED: method and signature (0067c130); fields from its allocation and stores.
	RbxSubMesh* GeometryBuilder::createIndexed(const float* vertices, unsigned vertexCount, const float* normals,
	    const float* colours, const float* texCoords, const unsigned short* indices16, const unsigned* indices32,
	    unsigned triangleCount, Vector3* minimum, Vector3* maximum)
	{
		boost::call_once(initializeGeometryContext, geometryOnce);
		GeometryContext* context = geometryContext;
		boost::recursive_mutex::scoped_lock lock(context->mutex);
		RbxSubMesh* result = new RbxSubMesh;
		result->parent = 0;
		result->vertexData = createVertexData(vertices, vertexCount, normals, colours, texCoords);
		result->useSharedVertices = false;
		unsigned indexCount = 3 * triangleCount;
		HardwareIndexBufferSharedPtr buffer = HardwareBufferManager::getSingleton().createIndexBuffer(
		    indices16 ? HardwareIndexBuffer::IT_16BIT : HardwareIndexBuffer::IT_32BIT, indexCount,
		    HardwareBuffer::HBU_STATIC_WRITE_ONLY, false);
		buffer->writeData(
		    0, buffer->getSizeInBytes(), indices16 ? static_cast<const void*>(indices16) : indices32, true);
		result->indexData->indexBuffer = buffer;
		result->indexData->indexCount = indexCount;
		result->indexData->indexStart = 0;
		{
			Vector3 low(1.0e9f, 1.0e9f, 1.0e9f), high(-1.0e9f, -1.0e9f, -1.0e9f);
			for (unsigned i = 0; i < 3 * vertexCount; i += 3)
			{
				if (low.x > vertices[i])
					low.x = vertices[i];
				if (low.y > vertices[i + 1])
					low.y = vertices[i + 1];
				if (low.z > vertices[i + 2])
					low.z = vertices[i + 2];
				if (high.x < vertices[i])
					high.x = vertices[i];
				if (high.y < vertices[i + 1])
					high.y = vertices[i + 1];
				if (high.z < vertices[i + 2])
					high.z = vertices[i + 2];
			}
			*minimum = low;
			*maximum = high;
			AxisAlignedBox bounds(low.x, low.y, low.z, high.x, high.y, high.z);
			result->bounds = bounds;
			result->radius = bounds.getHalfSize().length();
		}
		std::string name = "sms" + StringConverter::toString(context->counter++);
		context->names[result] = name;
		LogManager::getSingleton().logMessage("RBX cr " + name, LML_NORMAL, false);
		return result;
	}

	// Inferred receiver and signature; adapted from existing vertex-data implementation.
	Ogre::VertexData* GeometryBuilder::createVertexData(
	    const float* positions, unsigned int count, const float* normals, const float* colors, const float* texCoords)
	{
		Ogre::RenderSystem* rs = Ogre::Root::getSingleton().getRenderSystem();
		Ogre::VertexData* vd = new Ogre::VertexData();
		vd->vertexCount = count;
		Ogre::VertexDeclaration* decl = vd->vertexDeclaration;
		unsigned short source = 0;
		decl->addElement(source, 0, Ogre::VET_FLOAT3, Ogre::VES_POSITION);
		unsigned int vsize = Ogre::VertexElement::getTypeSize(Ogre::VET_FLOAT3);
		Ogre::HardwareVertexBufferSharedPtr vbuf = Ogre::HardwareBufferManager::getSingleton().createVertexBuffer(
		    vsize, vd->vertexCount, Ogre::HardwareBuffer::HBU_STATIC_WRITE_ONLY);
		vbuf->writeData(0, vbuf->getSizeInBytes(), positions, true);
		Ogre::VertexBufferBinding* bind = vd->vertexBufferBinding;
		bind->setBinding(source, vbuf);
		++source;
		if (colors)
		{
			std::vector<Ogre::uint32> colourData;
			colourData.resize(count);
			for (unsigned int i = 0; i < count; ++i)
			{
				float ca = colors[i * 4];
				float cb = colors[i * 4];
				float cg = colors[i * 4];
				float cr = colors[i * 4];
				Ogre::ColourValue c(cr, cg, cb, ca);
				rs->convertColourValue(c, &colourData[i]);
			}
			decl->addElement(source, 0, Ogre::VET_COLOUR, Ogre::VES_DIFFUSE);
			unsigned int csize = Ogre::VertexElement::getTypeSize(Ogre::VET_COLOUR);
			vbuf = Ogre::HardwareBufferManager::getSingleton().createVertexBuffer(
			    csize, vd->vertexCount, Ogre::HardwareBuffer::HBU_STATIC_WRITE_ONLY);
			vbuf->writeData(0, vbuf->getSizeInBytes(), &colourData[0], true);
			bind->setBinding(source, vbuf);
			++source;
		}
		if (normals)
		{
			decl->addElement(source, 0, Ogre::VET_FLOAT3, Ogre::VES_NORMAL);
			unsigned int size = Ogre::VertexElement::getTypeSize(Ogre::VET_FLOAT3);
			vbuf = Ogre::HardwareBufferManager::getSingleton().createVertexBuffer(
			    size, vd->vertexCount, Ogre::HardwareBuffer::HBU_STATIC_WRITE_ONLY);
			vbuf->writeData(0, vbuf->getSizeInBytes(), normals, true);
			bind->setBinding(source, vbuf);
			++source;
		}
		if (texCoords)
		{
			decl->addElement(source, 0, Ogre::VET_FLOAT2, Ogre::VES_TEXTURE_COORDINATES);
			unsigned int size = Ogre::VertexElement::getTypeSize(Ogre::VET_FLOAT2);
			vbuf = Ogre::HardwareBufferManager::getSingleton().createVertexBuffer(
			    size, vd->vertexCount, Ogre::HardwareBuffer::HBU_STATIC_WRITE_ONLY);
			vbuf->writeData(0, vbuf->getSizeInBytes(), texCoords, true);
			bind->setBinding(source, vbuf);
		}
		return vd;
	}

	// Creates a named manual mesh from raw geometry and sets its bounds.
	// INFERRED: name create (0067bcc0).
	MeshPtr GeometryBuilder::create(const char* name, const char* group, const float* vertices, unsigned vertexCount,
	    const float* normals, const float* colours, const float* texCoords, const Vector3* minimum,
	    const Vector3* maximum)
	{
		boost::call_once(initializeGeometryContext, geometryOnce);
		boost::recursive_mutex::scoped_lock lock(geometryContext->mutex);
		MeshPtr mesh = MeshManager::getSingleton().createManual(name, group, 0);
		update(mesh, vertices, vertexCount, normals, colours, texCoords, minimum, maximum);
		float radius;
		if (minimum && maximum)
		{
			mesh->_setBounds(
			    AxisAlignedBox(minimum->x, minimum->y, minimum->z, maximum->x, maximum->y, maximum->z), true);
			// INFERRED: written per component: the subtraction runs z, y, x (0067be44).
			Vector3 difference;
			difference.z = maximum->z - minimum->z;
			difference.y = maximum->y - minimum->y;
			difference.x = maximum->x - minimum->x;
			double r = sqrt(static_cast<double>(difference.squaredLength()));
			radius = static_cast<float>(r);
		}
		else
		{
			Vector3 low(1.0e9f, 1.0e9f, 1.0e9f), high(-1.0e9f, -1.0e9f, -1.0e9f);
			for (unsigned i = 0; i < 3 * vertexCount; i += 3)
			{
				if (low.x > vertices[i])
					low.x = vertices[i];
				if (low.y > vertices[i + 1])
					low.y = vertices[i + 1];
				if (low.z > vertices[i + 2])
					low.z = vertices[i + 2];
				if (high.x < vertices[i])
					high.x = vertices[i];
				if (high.y < vertices[i + 1])
					high.y = vertices[i + 1];
				if (high.z < vertices[i + 2])
					high.z = vertices[i + 2];
			}
			mesh->_setBounds(AxisAlignedBox(low.x, low.y, low.z, high.x, high.y, high.z), true);
			Vector3 difference;
			difference.z = high.z - low.z;
			difference.y = high.y - low.y;
			difference.x = high.x - low.x;
			radius = sqrt(difference.squaredLength());
		}
		mesh->_setBoundingSphereRadius(radius * 0.5f);
		mesh->load(false);
		return mesh;
	}
}
