// =============================================================================
// PartInstance.h
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/include/v8datamodel/PartInstance.h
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
#include "AppDraw/Part.h"
#include "v8world/Primitive.h" // INFERRED: 2008 PartInstance embeds Primitive at +0x228 (sizeof 0x404; part-embedded/v8datamodel/PartInstance.h)
#include "util/ContentId.h"    // INFERRED: 2008 PartInstance holds ContentId after SurfacesNeedAdorn
#include "AppDraw/SelectState.h"
#include "v8datamodel/PVInstance.h"
#include "v8datamodel/BrickColor.h"
#include "v8datamodel/Surfaces.h"
#include "v8world/World.h"
#include "v8world/IMoving.h"
#include "util/ICameraSubject.h"
#include "util/IRenderable.h"
#include "util/ISelectable3d.h"

namespace RBX
{
	struct CanAggregateChanged
	{
	public:
		const bool canClump;

	public:
		CanAggregateChanged(const CanAggregateChanged&);
		CanAggregateChanged(bool canAggregate)
			: canClump(canAggregate)
		{
		}
	};

	extern char sPart[];
	class PartInstance : public DescribedCreatable<PartInstance, PVInstance, sPart>,
						 public Notifier<PartInstance, CanAggregateChanged>,
						 public IMoving,
						 public IRenderable,
						 public virtual IPrimaryPart,
						 public virtual ICameraSubject,
						 public virtual ISelectable3d
	{
		friend class Surface;

	public:
		enum FormFactor
		{
			SYMETRIC,
			BRICK,
			PLATE
		};

	private:
		Part::PartType partType;
		FormFactor formFactor;
		BrickColor color;
		float transparency;
		float reflectance;
		bool locked;
		mutable Surfaces surfaces;
		float renderImportance;
		Primitive primitive; // INFERRED: embedded Primitive at +0x228 (sizeof(PartInstance)==0x404, part-embedded/v8datamodel/PartInstance.h)
		char _primitive_2008_tail[0x30]; // INFERRED: 2008 Primitive2008.h is 0xfc (+4B align) vs donor v8world/Primitive.h 0xd0; shortcut: pad until v8world/Primitive.h promotes to Primitive2008.h
		World* myWorld;
		float alphaModifier;
		ComputeProp<Part, PartInstance> PersistentPart;
		ComputeProp<bool, PartInstance> SurfacesNeedAdorn;
		ContentId contentId; // INFERRED: recovered member type after SurfacesNeedAdorn (part-embedded/v8datamodel/PartInstance.h)

	public:
		static bool showContactPoints; // 00975f89 (rbxgs patch name; tested by shouldRender3dAdorn 00599fa0)
		static bool highlightSleepParts;
		static bool highlightAwakeParts;
		static bool showAnchoredParts;
		static bool showPartCoord;
		static bool showUnalignedParts;
		static bool showSpanningTree;

		static const Reflection::PropDescriptor<PartInstance, float> prop_RenderImportance;
		static const Reflection::EnumPropDescriptor<PartInstance, Part::PartType> prop_shapeXml;
		static const Reflection::PropDescriptor<PartInstance, G3D::Color3> prop_Color;
		static const Reflection::PropDescriptor<PartInstance, BrickColor> prop_BrickColor;
		static const Reflection::PropDescriptor<PartInstance, float> prop_Transparency;
		static const Reflection::PropDescriptor<PartInstance, float> prop_Reflectance;
		static const Reflection::PropDescriptor<PartInstance, bool> prop_Locked;
		static const Reflection::PropDescriptor<PartInstance, bool> prop_CanCollide;
		static const Reflection::PropDescriptor<PartInstance, bool> prop_Anchored;
		static const Reflection::PropDescriptor<PartInstance, G3D::Vector3> prop_Size;
		static const Reflection::PropDescriptor<PartInstance, G3D::CoordinateFrame> prop_CFrame;
		static Reflection::SignalDesc<PartInstance, void(boost::shared_ptr<Instance>)> event_Touched;
		static Reflection::SignalDesc<PartInstance, void()> event_OutfitChanged;
		void outfitChanged();

	private:
		G3D::Vector3 xmlToUiSize(const G3D::Vector3&) const;
		G3D::Vector3 uiToXmlSize(const G3D::Vector3& uiSize) const;
		Part computePersistentPart() const;
		bool computeSurfacesNeedAdorn() const;
		void safeMove();
	public:
		PartInstance();
		virtual ~PartInstance();
		// INFERRED: 00598c20 (vtable slot 1 of PartInstance/Seat/SpawnLocation/FlagStand, part-embedded/v8datamodel/PartInstance.h)
		virtual void setName(const std::string& name);
	public:
		const Primitive* getPrimitive() const
		{
			return &primitive;
		}
		Primitive* getPrimitive()
		{
			return &primitive;
		}
		void setPartTypeUi(Part::PartType _type);
		void setPartSizeUi(const G3D::Vector3& uiSize);
		void setPartSizeUnjoined(const G3D::Vector3&);
		G3D::Vector3 getPartSizeUi() const;
		void setFormFactorUi(FormFactor value);
		void setTranslationUi(const G3D::Vector3& set);
		const G3D::Vector3& getTranslationUi() const;
		void setPartTypeXml(Part::PartType _type);
		Part::PartType getPartType() const
		{
			return partType;
		}
		void setPartSizeXml(const G3D::Vector3& value);
		const G3D::Vector3& getPartSizeXml() const;
		bool resize(NormalId, int);
		void writeResizeData(XmlState*);
		void setFormFactorXml(FormFactor value);
		FormFactor getFormFactor() const
		{
			return formFactor;
		}
		void setPhysics(const G3D::CoordinateFrame& value);
		void setPhysics(const G3D::CoordinateFrame& cf, const Velocity& vel);
		void setCoordinateFrame(const G3D::CoordinateFrame& value);
		const G3D::CoordinateFrame& getCoordinateFrame() const;
		float getMass();
		const Velocity& getVelocity() const;
		void setLinearVelocity(const G3D::Vector3& set);
		const G3D::Vector3& getLinearVelocity() const;
		void setRotationalVelocity(const G3D::Vector3& set);
		const G3D::Vector3& getRotationalVelocity() const;
		void setFriction(float friction);
		float getFriction() const;
		void setElasticity(float elasticity);
		float getElasticity() const;
		const Surfaces& getSurfaces() const;
		Surfaces& getSurfaces();
		Surface* getSurface(const G3D::Ray&, int&);
		bool getCanCollide() const;
		void setCanCollide(bool value);
		bool getAnchored() const;
		void setAnchored(bool value);
		bool getDragging() const;
		void setDragging(bool value);
		void join();
		void destroyJoints();
		float getRenderImportance() const
		{
			return renderImportance;
		}
		void setRenderImportance(float value);
		float getTransparencyXml() const
		{
			return transparency;
		}
		float getTransparencyUi() const
		{
			return (1.0f - transparency) * alphaModifier;
		}
		bool getIsTransparent() const
		{
			return getTransparencyUi() > 0.1f;
		}
		void setTransparency(float value);
		float getAlphaModifier() const { return alphaModifier; }
		void setAlphaModifier(float value);
		float getReflectance() const
		{
			return reflectance;
		}
		void setReflectance(float value);
		BrickColor getColor() const
		{
			return color;
		}
		void setColor(BrickColor value);
		G3D::Color3 getColor3() const
		{
			return color.color3();
		}
		void setColor3(const G3D::Color3& value)
		{
			setColor(BrickColor::closest(value));
		}
		bool getPartLocked() const
		{
			return locked;
		}
		void setPartLocked(bool value);
		const Part& getPart() const;
		float alpha() const
		{
			return 1.0f - getTransparencyUi();
		}
		bool lockedInPlace() const;
		bool aligned() const;
		G3D::CoordinateFrame worldSnapLocation() const;
		void onTouchThisStep(boost::shared_ptr<PartInstance> other);
		virtual void onCanAggregateChanged(bool canAggregate);
		virtual bool reportTouches() const;
		virtual void onAncestorChanged(const AncestorChanged& event);
		virtual bool askSetParent(const Instance*) const;
		virtual void onChildAdded(Instance* child);
		virtual void onGuidChanged();
		virtual const G3D::CoordinateFrame getLocation() const
		{
			return getCoordinateFrame();
		}
		virtual void onCameraNear(float distance);
		virtual void getCameraIgnorePrimitives(std::vector<const Primitive*>& primitives)
		{
			primitives.push_back(&primitive);
		}
		virtual bool shouldRender3dAdorn() const;
		virtual void render3dAdorn(Adorn* adorn);
		virtual void render3dSelect(Adorn* adorn, SelectState selectState);
		virtual bool isControllable() const;
		virtual PartInstance* getPrimaryPart()
		{
			return this;
		}
		virtual const PartInstance* getPrimaryPartConst() const
		{
			return this;
		}
		virtual void legacyTraverseState(const G3D::CoordinateFrame& parentState);
		virtual void onParentControllerChanged();
		virtual const Primitive* getBiggestPrimitive() const
		{
			return &primitive;
		}
		virtual bool hitTest(const G3D::Ray& worldRay, G3D::Vector3& worldHitPoint);
		virtual Extents getExtentsWorld() const;
		virtual Extents getExtentsLocal() const;
	private:
		void onSurfaceChanged(RBX::NormalId surfId);
		void writeSize(XmlState*);
		void raiseSurfacePropertyChanged(const RBX::Reflection::PropertyDescriptor&);

	public:
		static float plateHeight();
		static float brickHeight();
		static float cameraTransparentDistance();
		static float cameraTranslucentDistance();
		static bool nonNullInWorkspace(boost::shared_ptr<PartInstance> part);
		static PartInstance* fromPrimitive(Primitive* p);
		static const RBX::PartInstance* fromPrimitiveConst(const Primitive* p);
		static void primitivesToParts(const G3D::Array<Primitive*>&, std::vector<boost::weak_ptr<PartInstance>>&);
		static void primitivesToParts(const G3D::Array<Primitive*>& primitives, G3D::Array<boost::shared_ptr<PartInstance>>& parts);
		static void findParts(Instance* instance, std::vector<boost::weak_ptr<RBX::PartInstance>>& parts);
		static bool getLocked(Instance* instance);
		static void setLocked(Instance*, bool);
	private:
		static float defaultFriction();
		static float defaultElasticity();
	};
}
