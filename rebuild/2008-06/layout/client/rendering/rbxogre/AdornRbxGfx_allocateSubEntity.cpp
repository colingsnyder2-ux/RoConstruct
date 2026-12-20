// =============================================================================
// AdornRbxGfx_allocateSubEntity.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/rbxogre/AdornRbxGfx_allocateSubEntity.cpp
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

// INFERRED: owner class unknown (no header excerpt); file-local layout places the stored field at +0x274.
struct Func0067c510Self {
	char pad[0x274];
	int value;
};

extern "C" void __fastcall fn_0067c510(Func0067c510Self* self, int unusedEdx, int arg)
{
	self->value = arg;
}

// INFERRED: slot/signature from AdornRbxGfx2008.h; body shape (forward, copy x/y) mirrors drawFont2D 0066fda0.
#include "RbxGraphics/AdornRbxGfx2008.h"
#include "OgreRbx/VisualEngine2008.h"
#include "OgreRbx/VRbxFont2008.h"
#include <OgreSceneManager.h>
#include <OgreSceneNode.h>
#include <OgreParticleSystem.h>
#include <OgreParticleEmitter.h>
#include <OgreParticleSystemManager.h>
#include <OgreMaterialManager.h>
#include <OgreTechnique.h>
#include <OgrePass.h>
#include <OgreTextureUnitState.h>
#include <OgreLogManager.h>
#include <OgreStringConverter.h>
#include <OgreDataStream.h>
#include <stdio.h>
#include <stdlib.h>
#include <cmath>
#include <G3D/Sphere.h>
#include "OgreRbx/RbxEntity2008.h"
#include "AppUnit67C_2008/RbxSubEntity2008.h"

namespace RBX
{
	extern Ogre::SharedPtr<Ogre::RbxFont> font2d;

	Ogre::RbxSubEntity* AdornRbxGfx::allocateSubEntity()
	{
		Ogre::RbxSubEntity* subEntity;
		if (freeSubEntities.size() != 0)
		{
			subEntity = freeSubEntities[freeSubEntities.size() - 1];
			freeSubEntities.pop_back();
			usedSubEntities.push_back(subEntity);
			return subEntity;
		}
		subEntity = new Ogre::RbxSubEntity(entity);
		usedSubEntities.push_back(subEntity);
		return subEntity;
	}

#ifdef NATIVE_ADORN_ADDMESH_PENDING
	// The body below is the evidence-backed shape for when both land (names INFERRED: setSubMesh / mTransform).
	void AdornRbxGfx::addMesh(const Ogre::MeshPtr& mesh, const Ogre::Matrix4& transform, const Ogre::MaterialPtr& material)
	{
		for (int i = 0; i < mesh->getNumSubMeshes(); ++i)
		{
			Ogre::RbxSubEntity* subEntity = allocateSubEntity();
			subEntity->setSubMesh(mesh->getSubMesh(i));
			subEntity->mTransform = transform;
			subEntity->setMaterial(material);
			entity->func_0067da50(subEntity);
		}
	}
#endif

	// INFERRED name: 0055d0b0 (folded with RBX::LDraw2Lua::resolveMapPath, native-classes/LDrawPath.cpp) maps an asset
	namespace LDraw2Lua { std::string resolveMapPath(const char* path); }

	static std::string sparkleMaterialScript =
		"material sparkle/sparkleMatl\n"
		"{\n"
		"\ttechnique\n"
		"\t{\n"
		"\t\tpass\n"
		"\t\t{\n"
		"\t\t\tlighting off\n"
		"\t\t\tdepth_write off\n"
		"\t\t\tscene_blend add\n"
		"\n"
		"\t\t\ttexture_unit\n"
		"\t\t\t{\n"
		"\t\t\t\ttexture sparkle.png\n"
		"\t\t\t\tcolour_op modulate\n"
		"\t\t\t}\n"
		"\t\t}\n"
		"\t}\n"
		"}\n";
	static std::string sparkleParticleScript =
		"sparkle/sparkle1\n"
		"{\n"
		"\tquota\t40\n"
		"\tmaterial\tsparkle/sparkleMatl\n"
		"\tparticle_width\t1\n"
		"\tparticle_height\t1\n"
		"\tcull_each\tfalse\n"
		"\trenderer\tbillboard\n"
		"\tsorted\tfalse\n"
		"\tlocal_space\tfalse\n"
		"\titeration_interval\t0\n"
		"\tnonvisible_update_timeout\t0\n"
		"\tbillboard_type\tpoint\n"
		"\tbillboard_origin\tcenter\n"
		"\tbillboard_rotation_type\tvertex\n"
		"\tcommon_up_vector\t0 1 0\n"
		"\tpoint_rendering\tfalse\n"
		"\taccurate_facing\tfalse\n"
		"\n"
		"\temitter Point\n"
		"\t{\n"
		"\t\tangle\t180\n"
		"\t\tcolour\t0.3 0.3 0.3 .6\n"
		"\t\tcolour_range_start\t0.25 0.25 0.25 1\n"
		"\t\tcolour_range_end\t0.5 0.5 0.5 1\n"
		"\t\tdirection\t0 -1 0\n"
		"\t\temission_rate\t160\n"
		"\t\tposition\t0 0 0\n"
		"\t\tvelocity_min\t5\n"
		"\t\tvelocity_max\t10\n"
		"\t\tduration\t.2\n"
		"\t\ttime_to_live\t1\n"
		"\t}\n"
		"\n"
		"\taffector Rotator\n"
		"\t{\n"
		"\t\trotation_speed_range_end 360\n"
		"\t\trotation_range_start 0\n"
		"\t\trotation_range_end   360\n"
		"\t}\n"
		"\n"
		"}\n"
		;

	static std::string explosionMaterialScript =
		"material explosion/explosionMatl\n"
		"{\n"
		"\ttechnique\n"
		"\t{\n"
		"\t\tpass\n"
		"\t\t{\n"
		"\t\t\tlighting off\n"
		"\t\t\tdepth_write off\n"
		"\t\t\tscene_blend add\n"
		"\n"
		"\t\t\ttexture_unit\n"
		"\t\t\t{\n"
		"\t\t\t\ttexture explosion.png\n"
		"\t\t\t\tcolour_op modulate\n"
		"\t\t\t}\n"
		"\t\t}\n"
		"\t}\n"
		"}\n";
	static std::string explosionParticleScript =
		"explosion/explosion1\n"
		"{\n"
		"\tquota\t400\n"
		"\tmaterial\texplosion/explosionMatl\n"
		"\tparticle_width\t5\n"
		"\tparticle_height\t5\n"
		"\tcull_each\tfalse\n"
		"\trenderer\tbillboard\n"
		"\tsorted\tfalse\n"
		"\tlocal_space\tfalse\n"
		"\titeration_interval\t0\n"
		"\tnonvisible_update_timeout\t0\n"
		"\tbillboard_type\tpoint\n"
		"\tbillboard_origin\tcenter\n"
		"\tbillboard_rotation_type\tvertex\n"
		"\tcommon_up_vector\t0 1 0\n"
		"\tpoint_rendering\tfalse\n"
		"\taccurate_facing\tfalse\n"
		"\n"
		"\temitter Point\n"
		"\t{\n"
		"\t\tangle\t180\n"
		"\t\tcolour\t0.3 0.3 0.3 .6\n"
		"\t\tcolour_range_start\t0.25 0.25 0.25 1\n"
		"\t\tcolour_range_end\t0.5 0.5 0.5 1\n"
		"\t\tdirection\t0 -1 0\n"
		"\t\temission_rate\t20000\n"
		"\t\tposition\t0 0 0\n"
		"\t\tvelocity\t30\n"
		"\t\tvelocity_min\t20\n"
		"\t\tvelocity_max\t30\n"
		"\t\ttime_to_live\t0.3\n"
		"\t\ttime_to_live_min\t0.25\n"
		"\t\ttime_to_live_max\t0.35\n"
		"\t\tduration\t1.2\n"
		"\t\tduration_min\t1.2\n"
		"\t\tduration_max\t1.2\n"
		"\t\trepeat_delay\t10000\n"
		"\t\trepeat_delay_min\t10000\n"
		"\t\trepeat_delay_max\t10000\n"
		"\t}\n"
		"\n"
		"\taffector DeflectorPlane\n"
		"\t{\n"
		"\t\tplane_point\t0 0 0\n"
		"\t\tplane_normal\t0 1 0\n"
		"\t\tbounce\t0\n"
		"\t}\n"
		"\n"
		"\taffector DirectionRandomiser\n"
		"\t{\n"
		"\t\trandomness\t0\n"
		"\t\tscope\t1\n"
		"\t\tkeep_velocity\tfalse\n"
		"\t}\n"
		"}\n"
		;
	static Ogre::MaterialPtr explosionMaterial;

}
