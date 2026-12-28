// RbxAdornState.h
// Declares RbxAdornState.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// INFERRED (owner rule 2026-11-11): member, enum and method names are GLU's (normals/textureCoords/orientation/
#pragma once

#include <OgreString.h>
#include <OgreColourValue.h>
#include <OgreVector3.h>

namespace Ogre
{
	class ManualObject;
	class SceneManager;

	class RbxAdornState
	{
	public:
		enum NormalStyle {Smooth = 0, Flat = 1, None = 2};
		enum Orientation {Outside = 0, Inside = 1};
		enum DrawStyle {Point = 0, Line = 1, Fill = 2, Silhouette = 3};

		NormalStyle normals;                                                          // +0x00
		bool textureCoords;                                                           // +0x04
		Orientation orientation;                                                      // +0x08
		DrawStyle drawStyle;                                                          // +0x0c
		ColourValue colour;                                                           // +0x10 (-1: unset)
		Vector3 offset;                                                               // +0x20

		void setOffset(const Vector3& value); // 00685e10, INFERRED name.
		RbxAdornState();                                                              // 00685e30

		ManualObject* cylinder(SceneManager* manager, const String& name, ManualObject* object, float baseRadius,
		                       float topRadius, float height, int slices, int stacks);              // 00685ea0
		ManualObject* partialDisk(SceneManager* manager, const String& name, ManualObject* object, float innerRadius,
		                          float outerRadius, int slices, int loops, float startAngle,
		                          float sweepAngle);                                                // 00687860
		ManualObject* disk(SceneManager* manager, const String& name, ManualObject* object, float innerRadius,
		                   float outerRadius, int slices, int loops);                               // 0068b5c0
		ManualObject* sphere(SceneManager* manager, const String& name, ManualObject* object, float radius,
		                     int slices, int stacks);                                               // 006892d0
	};
}
