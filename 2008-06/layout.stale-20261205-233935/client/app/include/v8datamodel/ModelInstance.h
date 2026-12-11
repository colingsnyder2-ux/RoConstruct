// =============================================================================
// ModelInstance.h
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/include/v8datamodel/ModelInstance.h
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#pragma once
#include "v8datamodel/PVInstance.h"
#include "v8datamodel/ICameraOwner.h"
#include "util/IRenderable.h"
#include "util/ICameraSubject.h"
#include "util/ISelectable3d.h"
#include "util/Extents.h"

namespace RBX
{
	class IModelModifier;
	class Primitive;
	class PartInstance;

	extern char sModel[];
	class ModelInstance : public DescribedCreatable<ModelInstance, PVInstance, sModel>,
						  public IRenderable,
						  public virtual IPrimaryPart,
						  public virtual ICameraSubject,
						  public virtual ISelectable3d
	{
	private:
		mutable G3D::CoordinateFrame modelInPrimary;
		mutable PartInstance* primaryPart;
		boost::shared_ptr<PartInstance> candidatePrimaryPart;
		std::vector<IModelModifier*> modifiers;
		ComputeProp<float, ModelInstance> FlagHeight;
		ComputeProp<Extents, ModelInstance> LocalGridExtents;
		ComputeProp<Extents, ModelInstance> WorldGridExtents;

	public:
		static bool showModelCoord;

	private:
		void updatePrimaryPart(PartInstance* set) const;
		float computeFlagHeight() const;
		Extents computeLocalGridExtents() const;
		Extents computeWorldGridExtents() const;
		void dirtyAll() const;
		virtual bool shouldRender3dAdorn() const;
		virtual void render3dAdorn(Adorn* adorn);
		virtual void render3dSelect(Adorn* adorn, SelectState selectState);
	protected:
		virtual void onChildAdded(Instance* child);
		virtual void onChildRemoving(Instance* child);
		virtual void onDescendentAdded(Instance* instance);
		virtual void onDescendentRemoving(const boost::shared_ptr<Instance>& instance);
		virtual bool askSetParent(const Instance* instance) const;
	private:
		virtual void onLastChildRemoved()
		{
		}
	public:
		ModelInstance();
		virtual ~ModelInstance();
	public:
		template<class T> T* findModifierOfType() const
		{
			std::vector<IModelModifier*>::const_iterator end = modifiers.end();
			for (std::vector<IModelModifier*>::const_iterator iter = modifiers.begin(); iter != end; ++iter)
			{
				if (T* result = dynamic_cast<T*>(*iter))
					return result;
			}
			return NULL;
		}
		PartInstance* getPrimaryPartInternal() const;
		void setPrimaryPart(PartInstance* set);
		const G3D::CoordinateFrame& getModelInPrimary() const
		{
			return modelInPrimary;
		}
		void setModelInPrimary(const G3D::CoordinateFrame& set)
		{
			modelInPrimary = set;
		}
		virtual void onExtentsChanged() const;
		virtual const Primitive* getBiggestPrimitive() const;
		virtual bool hitTest(const G3D::Ray& worldRay, G3D::Vector3& worldHitPoint);
		virtual Extents getExtentsWorld() const
		{
			return WorldGridExtents;
		}
		virtual Extents getExtentsLocal() const
		{
			return LocalGridExtents;
		}
		virtual const G3D::CoordinateFrame getLocation() const;
		virtual void onCameraNear(float distance);
		virtual void getCameraIgnorePrimitives(std::vector<const Primitive*>& primitives);
		virtual PartInstance* getPrimaryPart()
		{
			return getPrimaryPartInternal();
		}
		virtual const PartInstance* getPrimaryPartConst() const
		{
			return getPrimaryPartInternal();
		}
		void setFrontAndTop(const G3D::Vector3&);
		void destroyIfNoParts(const ModelInstance*);
		void makeJoints();
		void breakJoints();
		float computeTotalMass() const;
		float computeLargestMoment() const;
		// INFERRED: registered by initializer 007f4530 (literal 'GetMass', BoundFuncDesc<ModelInstance, void(), 0>, target 00598cc0).
		void getMass();
	protected:
		virtual void legacyTraverseState(const G3D::CoordinateFrame& parentState);
	};
}
