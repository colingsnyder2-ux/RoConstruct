// QuadVolume.h
// Declares RenderSurfaceType, RenderSurfaceTypes, LevelBuilder, Purpose.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include "ViewNew/RenderBaseMesh.h"
#include "util/NormalId.h"
#include <G3D/Vector2int16.h>
#include <G3D/Rect2D.h>

namespace RBX
{
	namespace ViewNew
	{
		enum RenderSurfaceType
		{
			FLAT,
			GLUE,
			WELD,
			STUDS,
			INLET
		};

		class RenderSurfaceTypes
		{
		public:
			unsigned int data;
		public:
			RenderSurfaceTypes()
				: data(0)
			{
			}
		};

		class LevelBuilder
		{
			friend struct ::NativeViewNewLayout;
		public:
			enum Purpose
			{
				Surface,
				Decal,
				Shadow
			};
		protected:
			const G3D::Vector3 halfSize;                                             // +0x04
			const RenderSurfaceTypes surfaceTypes;                                   // +0x10
			const G3D::ReferenceCountedPointer<RenderBase::Mesh::Level> level;       // +0x14
		public:
			G3D::Vector2 textureScale;                                               // +0x18

		protected:
			LevelBuilder(G3D::ReferenceCountedPointer<RenderBase::Mesh::Level>& level, G3D::Vector3 size, RenderSurfaceTypes surfaceTypes); // 00500d80
		public:
			virtual void build(Purpose purpose);                                     // 00500d30
			void buildFace(NormalId normalId, Purpose purpose);                      // 00500ca0

			virtual void buildTop(Purpose purpose) = 0;
			virtual void buildBottom(Purpose purpose) = 0;
			virtual void buildLeft(Purpose purpose) = 0;
			virtual void buildRight(Purpose purpose) = 0;
			virtual void buildFront(Purpose purpose) = 0;
			virtual void buildBack(Purpose purpose) = 0;
		protected:
			// Per-face grid builder (template instances 004fbdb0.., one per face and vertex function). The bodies of
			// this and the strip overload below are in ViewNew/QuadVolumeFace.h, which the builder units include.
			template<NormalId id, class Function>
			void buildFace(Function function, G3D::Vector2int16 divisions, Purpose purpose);

			// One strip of the grid (inner instances 004fac10.., ret 0x30 plus the functor size): one vertex per grid
			// point through the vertex function, then a quad per cell, then the vertex references are released.
			template<NormalId id, class Function>
			void buildFace(Function function, G3D::Rect2D rect, const float depth, G3D::Vector2 textureOrigin, G3D::Vector2 textureExtent, const int axis, G3D::Vector2int16 divisions);

			// Builder-as-functor overload (instances 004f7bd0 / 004f7c80 WedgeBuilder, 004faa30 TorsoBuilder): copies
			// the builder argument, narrows the two counts to a Vector2int16 in the first count's slot and calls the
			// grid template (ret 0x30 / 0x34: builder by value, two counts, purpose).
			template<NormalId id, class Builder>
			void buildFace(Builder builder, const unsigned int x, const unsigned int y, Purpose purpose)
			{
				buildFace<id>(builder, G3D::Vector2int16(x, y), purpose);
			}

			// 004f1ff0: one out-of-line copy (jump table 004f2018, index type-1: GLUE 0 (default), WELD 0.5, STUDS 1, INLET 1.5),
			// called by every per-face grid instance of every builder unit, so a header-inline static (COMDAT).
			// Case order WELD, STUDS, INLET follows the code layout 004f2001/004f2008/004f200b.
			static float offset(RenderSurfaceType surfaceType)
			{
				switch (surfaceType)
				{
				case WELD:
					return 0.5f;
				case STUDS:
					return 1.0f;
				case INLET:
					return 1.5f;
				case GLUE:
					return 0.0f;
				default:
					return 0.0f;
				}
			}

			void appendQuadFromIndexArray(int a, int b, int c, int d);               // 00501000
			void appendQuadFromIndexArray(int a, int b, int c);                      // 00500fd0
			void appendQuadFromVertexIndices(unsigned int a, unsigned int b, unsigned int c, unsigned int d); // 00500eb0
			void appendQuadFromVertexIndices(unsigned int a, unsigned int b, unsigned int c);                 // 00500de0
		};
	}
}
