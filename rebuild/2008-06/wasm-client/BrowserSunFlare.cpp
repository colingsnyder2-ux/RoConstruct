// Port of G3D::Sky::renderLensFlare (native-classes/G3DSky.cpp:538) to the browser's Ogre scene: the same 12 lensflare.jpg
// discs plus the sun glow, same positions, sizes and colours, as additive billboards drawn after the world.
// Occlusion: G3D read 9 depth-buffer pixels; here 9 world rays (no depth readback in the browser).
#include <Ogre.h>
#include <cstdio>
#include <emscripten.h>
#include <G3D/GCamera.h>
#include <G3D/Ray.h>
#include "v8datamodel/Workspace.h"
#include "v8datamodel/Lighting2008.h"
#include "v8world/World.h"
#include "v8world/ContactManager.h"

namespace {
const float kDistance = 1000.0f;

float visibleSun(RBX::Workspace* ws, const G3D::Vector3& eye, const G3D::Vector3& sun) {
	const G3D::Vector3 side = sun.cross(G3D::Vector3::unitZ()).direction(), up = sun.cross(side);
	int visible = 0;
	for (int dx = -1; dx <= 1; ++dx) for (int dy = -1; dy <= 1; ++dy) {
		const G3D::Vector3 dir = (sun + side * (dx * 0.035f) + up * (dy * 0.035f)).direction();
		G3D::Vector3 point; bool inside = false;
		if (!ws->getWorld()->getContactManager().getHit(G3D::Ray::fromOriginAndDirection(eye, dir * 2048.0f), static_cast<const G3D::Array<const RBX::Primitive*>*>(NULL), NULL, point, inside))
			++visible;
	}
	return visible / 9.0f;
}

Ogre::BillboardSet* flareSet(Ogre::SceneManager* sm, const char* name, const char* texture, int count) {
	if (sm->hasBillboardSet(name)) return sm->getBillboardSet(name);
	Ogre::MaterialPtr material = Ogre::MaterialManager::getSingleton().getByName(name);
	if (material.isNull()) {
		material = Ogre::MaterialManager::getSingleton().create(name, "General");
		Ogre::Pass* pass = material->getTechnique(0)->getPass(0);
		pass->setLightingEnabled(false);
		pass->setDepthCheckEnabled(false);
		pass->setDepthWriteEnabled(false);
		pass->setSceneBlending(Ogre::SBT_ADD);
		pass->setFog(true, Ogre::FOG_NONE);
		pass->createTextureUnitState(texture)->setTextureAddressingMode(Ogre::TextureUnitState::TAM_CLAMP);
	}
	Ogre::BillboardSet* set = sm->createBillboardSet(name, count);
	set->setMaterialName(name);
	set->setRenderQueueGroup(Ogre::RENDER_QUEUE_9);   // after the world, like the 2008 pass after transparentPass
	for (int i = 0; i < count; ++i) set->createBillboard(Ogre::Vector3::ZERO);
	const Ogre::String nodeName = Ogre::String(name) + "Node";
	Ogre::SceneNode* node = sm->hasSceneNode(nodeName) ? sm->getSceneNode(nodeName) : sm->getRootSceneNode()->createChildSceneNode(nodeName);
	node->attachObject(set);
	return set;
}

void place(Ogre::BillboardSet* set, int i, const G3D::Vector3& at, float radius, float r, float g, float b) {
	Ogre::Billboard* billboard = set->getBillboard(i);
	billboard->setPosition(Ogre::Vector3(at.x, at.y, at.z) * kDistance);
	billboard->setDimensions(radius * 2 * kDistance, radius * 2 * kDistance);
	billboard->setColour(Ogre::ColourValue(G3D::min(r, 1.0f), G3D::min(g, 1.0f), G3D::min(b, 1.0f)));
}

// Shared screen (page feature): Module.rbxScreen = [cx,cy,cz,w,h] is a world rectangle facing +z. The page's video sits behind
// the canvas and the engine punches a see-through (colour and alpha 0), depth-tested hole there after the world.
// Both canvases are alpha-composited for this, so queue 80 first puts alpha 1 on every pixel (adds black, alpha 1).
Ogre::ManualObject* screenQuad(Ogre::SceneManager* sm, const char* name, bool isFill, Ogre::uint8 queue) {
	if (sm->hasManualObject(name)) return sm->getManualObject(name);
	Ogre::MaterialPtr material = Ogre::MaterialManager::getSingleton().getByName(name);
	if (material.isNull()) material = Ogre::MaterialManager::getSingleton().create(name, "General");
	Ogre::Pass* pass = material->getTechnique(0)->getPass(0);
	pass->setLightingEnabled(false);
	pass->setFog(true, Ogre::FOG_NONE);
	pass->setDepthCheckEnabled(!isFill);
	pass->setDepthWriteEnabled(!isFill);
	if (isFill) pass->setSceneBlending(Ogre::SBF_ONE, Ogre::SBF_ONE);
	Ogre::ManualObject* object = sm->createManualObject(name);
	object->setDynamic(true);
	object->setUseIdentityProjection(isFill);
	object->setUseIdentityView(isFill);
	object->setRenderQueueGroup(queue);
	object->setCastShadows(false);
	object->begin(name, Ogre::RenderOperation::OT_TRIANGLE_LIST);
	for (int i = 0; i < 6; ++i) {   // fill: the whole screen; hole: placed by screenHole
		static const float full[6][2] = { {-1, 1}, {-1, -1}, {1, -1}, {-1, 1}, {1, -1}, {1, 1} };
		object->position(full[i][0], full[i][1], 0);
		object->colour(0, 0, 0, isFill ? 1.0f : 0.0f);
	}
	object->end();
	object->setBoundingBox(Ogre::AxisAlignedBox(-1e6f, -1e6f, -1e6f, 1e6f, 1e6f, 1e6f));
	sm->getRootSceneNode()->attachObject(object);
	return object;
}

// The camera is the one this frame renders with: the page calls rbx_sun_flare and then rbx_render, no step between.
void screenHole(Ogre::SceneManager* sm, RBX::Workspace* ws, RBX::Lighting* light) {
	sm->getRenderQueue()->getQueueGroup(Ogre::RENDER_QUEUE_8)->setShadowsEnabled(false);
	sm->getRenderQueue()->getQueueGroup(Ogre::RENDER_QUEUE_9)->setShadowsEnabled(false);
	screenQuad(sm, "rbxScreenFill", true, Ogre::RENDER_QUEUE_8);
	Ogre::ManualObject* hole = screenQuad(sm, "rbxScreenHole", false, Ogre::RENDER_QUEUE_9);
	double v[5];
	const int on = EM_ASM_INT({
		const r = Module.rbxScreen;
		if (!r) return 0;
		for (let i = 0; i < 5; i++) HEAPF64[($0 >> 3) + i] = +r[i];
		return 1;
	}, v);
	hole->setVisible(on != 0 && ws != NULL);
	if (!on || !ws) return;
	const float x = v[0], y = v[1], z = v[2], hw = v[3] * 0.5f, hh = v[4] * 0.5f;
	const G3D::Vector3 c[4] = { G3D::Vector3(x - hw, y + hh, z), G3D::Vector3(x + hw, y + hh, z),
		G3D::Vector3(x + hw, y - hh, z), G3D::Vector3(x - hw, y - hh, z) };   // TL, TR, BR, BL
	static const int order[6] = { 0, 3, 2, 0, 2, 1 };
	hole->beginUpdate(0);
	// Premultiplied black with alpha 1 - L shows the video at L, lightly influenced by ambient + sun (never below 82%).
	float lit = 1;
	if (light) {
		const G3D::LightingParameters& sky = light->getSkyParameters();
		const G3D::Color3 sum = sky.ambient + sky.lightColor * G3D::max(0.0f, sky.lightDirection.direction().z);
		lit = G3D::clamp(0.75f + 0.25f * (0.3f * sum.r + 0.59f * sum.g + 0.11f * sum.b), 0.82f, 1.0f);
	}
	for (int i = 0; i < 6; ++i) { hole->position(c[order[i]].x, c[order[i]].y, c[order[i]].z); hole->colour(0, 0, 0, 1 - lit); }
	hole->end();
	const G3D::CoordinateFrame frame = ws->getGCamera().getCoordinateFrame();
	const double t = tan(ws->getGCamera().getFieldOfView() * 0.5);
	double px[8], clip[12];   // px, clip x/y: fractions of the view height from its centre; clip w: view depth
	bool behind = false;
	for (int i = 0; i < 4; ++i) {
		const G3D::Vector3 local = frame.pointToObjectSpace(c[i]);
		clip[i * 3] = local.x / t * 0.5;
		clip[i * 3 + 1] = -local.y / t * 0.5;
		clip[i * 3 + 2] = -local.z;
		if (local.z > -0.5f) { behind = true; continue; }
		px[i * 2] = clip[i * 3] / clip[i * 3 + 2];
		px[i * 2 + 1] = clip[i * 3 + 1] / clip[i * 3 + 2];
	}
	// Homogeneous corners, every frame (W may be <= 0): X/W, Y/W are the canvas CSS pixel.
	EM_ASM({
		if (!Module.rbxScreenClip) return;
		const b = Module.canvas.getBoundingClientRect(); const a = [];
		for (let i = 0; i < 4; i++) {
			const v = ($0 >> 3) + i * 3; const w = HEAPF64[v + 2];
			a.push(HEAPF64[v] * b.height + w * b.width / 2); a.push(HEAPF64[v + 1] * b.height + w * b.height / 2); a.push(w);
		}
		Module.rbxScreenClip(...a);
	}, clip);
	if (behind) return;   // rbxScreenCorners: nothing while a corner is behind the camera
	EM_ASM({
		if (!Module.rbxScreenCorners) return;
		const b = Module.canvas.getBoundingClientRect(); const a = [];
		for (let i = 0; i < 8; i++) a.push(HEAPF64[($0 >> 3) + i] * b.height + (i & 1 ? b.height : b.width) / 2);
		Module.rbxScreenCorners(...a);
	}, px);
}
}

// Called by the page before each rbx_render. ids are rbx_tree_children ids of the Workspace and Lighting services;
// on = the "Lens flare" setting; castRays = refresh the occlusion this frame (the rays cost ~0.8 ms).
static float sunFlare(uintptr_t workspaceId, uintptr_t lightingId, int on, int castRays) {
	static float seen = 0;
	Ogre::SceneManagerEnumerator::SceneManagerIterator managers = Ogre::Root::getSingleton().getSceneManagerIterator();
	Ogre::SceneManager* sm = NULL;
	while (managers.hasMoreElements()) { Ogre::SceneManager* each = managers.getNext(); if (each->hasCamera("Camera")) sm = each; }
	if (!sm) return 0;
	RBX::Workspace* ws = static_cast<RBX::Workspace*>(reinterpret_cast<RBX::Instance*>(workspaceId));
	RBX::Lighting* light = static_cast<RBX::Lighting*>(reinterpret_cast<RBX::Instance*>(lightingId));
	try { screenHole(sm, ws, light); } catch (const std::exception& e) { static bool told = false; if (!told) { told = true; std::fprintf(stderr, "[screen] %s\n", e.what()); } }
	G3D::Vector3 sun, look, eye;
	float brightness = 0, target = 0;
	G3D::Color3 emissive;
	if (on && ws && light && ws->getWorld()) {
		const G3D::LightingParameters& sky = light->getSkyParameters();
		sun = (sky.physicallyCorrect ? sky.trueSunPosition : sky.sunPosition).direction();
		const G3D::CoordinateFrame frame = ws->getGCamera().getCoordinateFrame();
		eye = frame.translation; look = frame.lookVector();
		emissive = sky.emissiveScale;
		brightness = sqrtf(G3D::max(sun.y * 4.0f, 0.0f));
		// 2008 sampled the depth buffer around the sun's pixel, so a sun outside the window drew nothing
		const G3D::Vector3 local = frame.vectorToObjectSpace(sun);
		const float t = static_cast<float>(tan(ws->getGCamera().getFieldOfView() * 0.5)) * -local.z;
		if (sun.y >= -0.1f && local.z < 0 && fabsf(local.y) < t && fabsf(local.x) < t * sm->getCamera("Camera")->getAspectRatio()) {
			if (castRays) seen = visibleSun(ws, eye, sun);
			target = seen;
		}
	}
	if (target <= 0 || !on) {   // 2008: nothing is drawn unless some of the 9 samples see the sun
		if (sm->hasBillboardSet("rbxflareDisc")) sm->getBillboardSet("rbxflareDisc")->setVisible(false);
		if (sm->hasBillboardSet("rbxflareSun")) sm->getBillboardSet("rbxflareSun")->setVisible(false);
		return target;
	}
	static const float position[] = { .5f, .5f, -.25f, -.75f, .45f, .6f, -.5f, -.1f, .55f, -1.5f, -2, 1 };
	static const float size[]     = { .12f, .05f, .02f, .02f, .02f, .02f, .01f, .01f, .01f, .01f, .01f, .05f };
	static const float color[][3] = { {6,4,0}, {6,4,0}, {0,12,0}, {0,12,0}, {0,12,0}, {0,12,0}, {10,0,0}, {0,12,0}, {10,0,0},
		{2.5f,3.3f,3.7f}, {3.1f,4.3f,2.9f}, {3.1f,4.3f,2.9f} };
	// Stencil shadows run per queue group, and the Rbx scene manager allows one caster search per light and frame.
	sm->getRenderQueue()->getQueueGroup(Ogre::RENDER_QUEUE_9)->setShadowsEnabled(false);
	Ogre::BillboardSet* discs = flareSet(sm, "rbxflareDisc", "lensflare.jpg", 12);
	Ogre::BillboardSet* glow = flareSet(sm, "rbxflareSun", "sun.jpg", 1);
	const float k = brightness / 255.0f;
	for (int i = 0; i < 12; ++i)
		place(discs, i, look + (look - sun) * position[i], size[i], color[i][0] * emissive.r * k, color[i][1] * emissive.g * k, color[i][2] * emissive.b * k);
	place(glow, 0, sun, .13f, emissive.r * target * .5f, emissive.g * target * .5f, emissive.b * target * .5f);
	Ogre::BillboardSet* sets[] = { discs, glow };
	for (int s = 0; s < 2; ++s) {
		sets[s]->getParentSceneNode()->setPosition(eye.x, eye.y, eye.z);
		sets[s]->_updateBounds();
		sets[s]->setVisible(true);
	}
	return target;
}

extern "C" EMSCRIPTEN_KEEPALIVE float rbx_sun_flare(uintptr_t workspaceId, uintptr_t lightingId, int on, int castRays) {
	try {
		return sunFlare(workspaceId, lightingId, on, castRays);
	} catch (const std::exception& e) {   // a missing texture must not stop the frame loop
		static bool told = false;
		if (!told) { told = true; std::fprintf(stderr, "[flare] %s\n", e.what()); }
		return 0;
	}
}
