// =============================================================================
// ViewRbxGfxConstructor2008.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/ViewRbxGfxConstructor2008.cpp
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

// INFERRED: constructor identity from unique exact candidate, RTTI vtable and original caller.
#undef OGRE_NONCLIENT_BUILD
#define NOMINMAX
#include "RenderLib/ViewNew2008.h"
#include "RenderLib/RenderSceneNew2008.h"
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/Lighting2008.h"
#include "v8tree/Service.h"
#include <boost/bind.hpp>
namespace RBX { namespace ViewNew {
		ViewRbxGfx::ViewRbxGfx(boost::shared_ptr<DataModel> dm) : ViewBase(dm), skyValid(false) {
			renderLibScene.reset(new RenderNew::RenderScene);
			textureManager.reset(new G3D::TextureManager(0xa00000));
			sceneManager.reset(new RenderBase::SimpleSceneManager(renderLibScene.get()));
			materialFactory.reset(new MaterialFactory(textureManager.get()));
			renderLibScene->setThrottle(0.f,0.f,false,0.f);
			Lighting* lighting = ServiceProvider::create<Lighting>(dm.get());
			lightingChangedConnection = Lighting::event_LightingChanged.connect(lighting, boost::bind(&ViewRbxGfx::invalidateLighting,this,_1),10);
			dm->getWorkspace()->visitDescendents(boost::bind(&ViewRbxGfx::onWorkspaceDescendentAdded,this,_1));
			workspaceDescendentAddedConnection = Instance::event_descendentAdded.connect(
				dm->getWorkspace(),
				boost::bind(&ViewRbxGfx::onWorkspaceDescendentAdded,this,_1),
				10);
		}
}}

// INFERRED: original relocations 0055d0b0 / 00551920 / 00551a30; descriptive names only.
extern std::string makeAssetPath(const char*);
extern RBX::TextureProxyBase* createPartTexture(G3D::TextureManager*, const std::string&, bool);
extern RBX::TextureProxyBase* createStripTexture(G3D::TextureManager*, const std::string&);
namespace RBX { namespace ViewNew {
		MaterialFactory::MaterialFactory(G3D::TextureManager* textureManager) {
			surfacesTexture = createPartTexture(textureManager, makeAssetPath("textures\\surfaces.png"), true);
			fileMeshTexture = createPartTexture(textureManager, makeAssetPath("textures\\JohnTex.png"), false);
			megaTexture = createStripTexture(textureManager, makeAssetPath("textures\\SurfacesStrip.png"));
		}
}}
