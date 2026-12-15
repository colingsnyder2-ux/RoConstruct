// GL calls route to the same gl4es context as the GL RenderSystem (build_gl4es_ogre.py); must precede glew.h.
#include "gl4es_routing.h"
// Pure 2008 Roblox Ogre::VisualEngine + RBX::ViewNew::ViewRbxGfx browser host.
// Delegates 100% of rendering to compiled 2008 ViewRbxGfx -> RenderNew::RenderScene -> Ogre::RbxSceneManager.
#include <emscripten.h>
#include <emscripten/html5.h>
#include <cstdio>
#include <cstring>
#include <vector>
#include <map>
#include <string>
#include <cmath>
#include <algorithm>
#include <cstdlib>

#include "Ogre.h"
#include "OgreImageCodec.h"
#include "OgreGLPlugin.h"
#include "OgreParticleFXPlugin.h"
#include "OgreRbx/RbxSceneManager2008.h"
#include "OgreRbx/VisualEngine2008.h"
#include "OgreRbxNode/TwoDManager2008.h"
#undef Status
#undef None
#undef MAX_LIGHTS
#include "RenderLib/ViewNew2008.h"
#include "RbxGraphics/AdornRbxGfx2008.h"
#include "v8datamodel/DataModel.h"
#include <G3D/GCamera.h>
#include "util/ContentProvider.h"
#include "util/IMetric.h"
#include "CRenderSettings.h"
namespace RBX { namespace ViewNew { extern bool useBevels; } }

namespace RBX { extern ContentProvider* guiContentProvider; }   // 00974d74
namespace RBX { extern bool shadowsEnabled; }   // 0096de64 (NativeGlobalData2008.cpp)

extern "C" {
unsigned char* stbi_load_from_memory(unsigned char const* buffer, int len, int* x, int* y, int* comp, int req_comp);
void stbi_image_free(void* retval_from_stbi_load);
const char* stbi_failure_reason(void);
}

namespace Ogre {
class Rbx2008ImageCodec : public ImageCodec {
	String extension;
public:
	Rbx2008ImageCodec(const char* type) : extension(type) {}
	String getType() const { return extension; }
	DecodeResult decode(DataStreamPtr& input) const {
		MemoryDataStream encoded(input);
		int width = 0, height = 0, channels = 0;
		unsigned char* probe = stbi_load_from_memory(encoded.getPtr(), (int)encoded.size(), &width, &height, &channels, 0);
		if (!probe) OGRE_EXCEPT(Exception::ERR_INVALIDPARAMS, stbi_failure_reason(), "Rbx2008ImageCodec::decode");
		int outCh = (channels == 4 || channels == 2) ? 4 : 3;
		ImageData* metadata = new ImageData;
		metadata->width = width;
		metadata->height = height;
		metadata->format = (outCh == 4) ? PF_BYTE_RGBA : PF_BYTE_RGB;
		metadata->size = (size_t)width * (size_t)height * (size_t)outCh;
		MemoryDataStreamPtr decoded(new MemoryDataStream(metadata->size));
		unsigned char* dst = decoded->getPtr();
		if (channels == outCh) {
			std::memcpy(dst, probe, metadata->size);
		} else {
			for (int i = 0; i < width * height; ++i) {
				unsigned char r = probe[i * channels];
				unsigned char g = (channels >= 3) ? probe[i * channels + 1] : r;
				unsigned char b = (channels >= 3) ? probe[i * channels + 2] : r;
				dst[i * outCh + 0] = r;
				dst[i * outCh + 1] = g;
				dst[i * outCh + 2] = b;
				if (outCh == 4) dst[i * outCh + 3] = (channels == 2) ? probe[i * 2 + 1] : 255;
			}
		}
		stbi_image_free(probe);
		return DecodeResult(decoded, CodecDataPtr(metadata));
	}
	DataStreamPtr code(MemoryDataStreamPtr&, CodecDataPtr&) const {
		OGRE_EXCEPT(Exception::ERR_NOT_IMPLEMENTED, "encode unused", "Rbx2008ImageCodec::code");
	}
	void codeToFile(MemoryDataStreamPtr&, const String&, CodecDataPtr&) const {
		OGRE_EXCEPT(Exception::ERR_NOT_IMPLEMENTED, "encode unused", "Rbx2008ImageCodec::codeToFile");
	}
};
static void registerRbx2008ImageCodecs() {
	static Rbx2008ImageCodec png("png"), jpg("jpg"), jpeg("jpeg");
	Codec::registerCodec(&png);
	Codec::registerCodec(&jpg);
	Codec::registerCodec(&jpeg);
}

// 00678510 Ogre::getVideoMemory (OgreVisualEngine.cpp): queries IDirectDraw2::GetAvailableVidMem once and caches it.
// The browser has no DirectDraw COM server, so CoCreateInstance(CLSID_DirectDraw) takes the 2008 failure path:
// sVideoMemory stays 0 (AdornRbxGfx::prepareRenderPass then uses its 5000-particle budget).
static DWORD sVideoMemory;    // 0097db4c
static bool sVideoMemoryQueried;      // 0097db50
DWORD getVideoMemory() {
	if (!sVideoMemoryQueried)
		sVideoMemoryQueried = true;
	return sVideoMemory;
}
} // namespace Ogre
extern bool loadTexture(const Ogre::String& filename, Ogre::Image& image);

namespace RBX {
namespace RenderNew {
class TextureProxy {
public:
	static void shadePixel(const G3D::Color3uint8& base, G3D::Color3uint8& lighting);
};
bool loadTexture(const std::string& filename, Ogre::Image& image) {
	return ::loadTexture(filename, image);
}
int nextPowerOfTwo(int n) {
	int p = 1;
	while (p < n && p < 4096) p <<= 1;
	return p;
}
// 2008 collector (releaseUnusedResources 006792b0, OgreVisualEngine.cpp): a texture only the manager and the resource system
// still reference is REMOVED. unloadUnreferencedResources() merely unloaded it; the manual textures (shadeTex, TextureAtlas)
// have no file to reload from, so after a place switch the next view's materials hit "Error loading texture ... Texture
// layer will be blank" and every brick lost its shade/stud atlas.
void collectUnusedTextures() {
	if (!Ogre::TextureManager::getSingletonPtr()) return;
	Ogre::TextureManager& tm = Ogre::TextureManager::getSingleton();
	std::vector<Ogre::String> names;
	Ogre::ResourceManager::ResourceMapIterator it = tm.getResourceIterator();
	while (it.hasMoreElements()) {
		Ogre::ResourcePtr r = it.getNext();
		if (r.useCount() == Ogre::ResourceGroupManager::RESOURCE_SYSTEM_NUM_REFERENCE_COUNTS + 1 &&
		    r->getGroup() != Ogre::ResourceGroupManager::INTERNAL_RESOURCE_GROUP_NAME)
			names.push_back(r->getName());
	}
	for (size_t i = 0; i < names.size(); ++i) tm.remove(names[i]);
}
} // namespace RenderNew
namespace Render {
class TextureProxy {
public:
	static void shadePixel(const G3D::Color3uint8& base, G3D::Color3uint8& lighting);
};
void TextureProxy::shadePixel(const G3D::Color3uint8& base, G3D::Color3uint8& lighting) {
	RBX::RenderNew::TextureProxy::shadePixel(base, lighting);
}
} // namespace Render
} // namespace RBX

namespace {

class RbxBrowserSceneManager : public Ogre::RbxSceneManager {
public:
	RbxBrowserSceneManager(const Ogre::String& name) : Ogre::RbxSceneManager(name) {}
	void renderSingleObject(const Ogre::Renderable* renderable, const Ogre::Pass* pass, bool iterate,
	                        const Ogre::LightList* lights = 0) {
		Ogre::SceneManager::renderSingleObject(renderable, pass, iterate, lights);
	}
	// A part flung to a NaN/inf position gives its sub-entity a NaN world box; the stencil pass then extrudes it and
	// Ogre's AxisAlignedBox::setExtents assert aborts (our Ogre keeps asserts; the 2008 release Ogre had them compiled
	// out and simply drew garbage for that one caster). Drop such casters from the shadow list instead.
	const ShadowCasterList& findShadowCastersForLight(const Ogre::Light* light, const Ogre::Camera* camera) {
		const ShadowCasterList& all = Ogre::RbxSceneManager::findShadowCastersForLight(light, camera);
		finiteCasters.clear();
		for (ShadowCasterList::const_iterator i = all.begin(); i != all.end(); ++i) {
			const Ogre::AxisAlignedBox& b = (*i)->getWorldBoundingBox();
			if (b.isNull() || b.isInfinite()) { finiteCasters.push_back(*i); continue; }
			const Ogre::Vector3 &mn = b.getMinimum(), &mx = b.getMaximum();
			if (mn.x <= mx.x && mn.y <= mx.y && mn.z <= mx.z &&   // false for any NaN
			    Ogre::Math::Abs(mn.x) < 1e18f && Ogre::Math::Abs(mn.y) < 1e18f && Ogre::Math::Abs(mn.z) < 1e18f &&
			    Ogre::Math::Abs(mx.x) < 1e18f && Ogre::Math::Abs(mx.y) < 1e18f && Ogre::Math::Abs(mx.z) < 1e18f)
				finiteCasters.push_back(*i);
		}
		return finiteCasters;
	}
	ShadowCasterList finiteCasters;
};

class RbxBrowserSceneFactory : public Ogre::RbxSceneManagerFactory {
public:
	Ogre::SceneManager* createInstance(const Ogre::String& name) { return new RbxBrowserSceneManager(name); }
};

Ogre::Root* gRoot = 0;
Ogre::RenderWindow* gWindow = 0;
Ogre::SceneManager* gScene = 0;
Ogre::Camera* gCamera = 0;
Ogre::Viewport* gViewport = 0;
Ogre::VisualEngine* gVisualEngine = 0;
RBX::ViewNew::ViewRbxGfx* gView = 0;
RBX::AdornRbxGfx* gAdorn = 0;
boost::weak_ptr<RBX::DataModel> gDataModel;

// The host window's RBX::IMetric, the role CRobloxWnd (+0x58) plays: DataModel::renderPass2d 0057a1b0 draws
// nothing without one. Names follow CRobloxWnd::getMetric 0045df10; unknown names give "" as the target does.
class BrowserMetric : public RBX::IMetric {
public:
	std::string getMetric(const std::string& name) const {
		if (name == "graphicsMode") return "OpenGL experimental";   // the rggl.dll (Ogre GL) mode this host runs
		if (name == "videoMemory") {
			char buffer[32];
			std::snprintf(buffer, sizeof(buffer), "%d", int(Ogre::getVideoMemory()));
			return buffer;
		}
		return "";
	}
};
BrowserMetric gMetric;

} // namespace

namespace RBXBrowserOgre {

int init() {
	if (gRoot) return 1;
	try {
		gRoot = new Ogre::Root("", "", "roconstruct2008_ogre.log");
		// Browser: the 2008 Ogre.log was a file; here every line is echoed to the page console. A Crossroads load wrote
		// ~1600 "RBX cr <mesh>" lines (OgreGeometryIndexed2008.cpp, LML_NORMAL), ~0.25 s of load CPU (profile 2026-12-08).
		// LL_LOW keeps LML_CRITICAL (Ogre exceptions/errors) and drops the normal/trivial lines.
		Ogre::LogManager::getSingleton().setLogDetail(Ogre::LL_LOW);
		Ogre::sRoot = gRoot;
		Ogre::registerRbx2008ImageCodecs();
		gRoot->installPlugin(new Ogre::GLPlugin());
		// Plugin_ParticleFX.dll in the 2008 plugins: Explosion/Fire particle systems use its emitters and affectors.
		gRoot->installPlugin(new Ogre::ParticleFXPlugin());
		gRoot->setRenderSystem(gRoot->getAvailableRenderers()->front());
		gWindow = gRoot->initialise(true, "ROBLOX");

		Ogre::ResourceGroupManager& rgm = Ogre::ResourceGroupManager::getSingleton();
		rgm.addResourceLocation("/", "FileSystem", "General");
		rgm.addResourceLocation("/assets", "FileSystem", "General");
		rgm.addResourceLocation("/content", "FileSystem", "General");
		rgm.addResourceLocation("/content/sky", "FileSystem", "General");
		rgm.addResourceLocation("/content/textures", "FileSystem", "General");
		rgm.initialiseAllResourceGroups();

		static RbxBrowserSceneFactory rbxFactory;
		gRoot->addSceneManagerFactory(&rbxFactory);
		gScene = gRoot->createSceneManager("RbxSceneManager", "RoConstructScene");

		gCamera = gScene->createCamera("Camera");
		gCamera->setNearClipDistance(0.5f);
		gCamera->setFarClipDistance(4000.0f);
		gCamera->setFOVy(Ogre::Degree(70.0f));
		gViewport = gWindow->addViewport(gCamera);
		gViewport->setBackgroundColour(Ogre::ColourValue(0.49f, 0.72f, 0.98f));

		gVisualEngine = new Ogre::VisualEngine();
		gVisualEngine->sceneManager = gScene;
		gVisualEngine->camera = gCamera;
		gVisualEngine->renderTarget = gWindow;
		gVisualEngine->viewport = gViewport;
		gVisualEngine->twoD = new Ogre::TwoDManager();
		gVisualEngine->twoD->setup(gScene, gWindow, 100, true, false);
		gVisualEngine->useLargeVertexBuffer = false;
		gVisualEngine->useLargeVertexBufferAdorn = false;
		gVisualEngine->supportDepthBias = true;
		// CRobloxWnd renderer init (0045ceab..0045ced1): shadowsEnabled 0096de64 = (CRenderSettings ShadowMode +0x13c
		// != 2 Off); when set, VisualEngine +0x7f8 = 0. This host runs the reference settings (Shadow: On, Bevels: On).
		// Without it BrickMesh 004e53c0 never builds its shadow box (004e3570) and bricks cast no stencil shadows.
		RBX::shadowsEnabled = true;
		gVisualEngine->largeVertexBufferSetting = 0;
		return 1;
	} catch (const Ogre::Exception& e) {
		std::fprintf(stderr, "[Ogre] init failed: %s\n", e.getFullDescription().c_str());
		return 0;
	}
}

void bindDataModel(boost::shared_ptr<RBX::DataModel> dm) {
	delete gAdorn;
	gAdorn = 0;
	delete gView;
	gView = 0;
	gDataModel = dm;
	if (!gScene || !dm) return;
	// A new document gets a new AdornRbxGfx whose mesh cache restarts at 0, but ~AdornRbxGfx 00673a90 leaves its meshes
	// ("<scene>bmsh0" ...) in the MeshManager. Each CRobloxWnd had its own scene manager (own name), so the exe never
	// met the name twice; this host reuses one scene, so drop the previous view's adorn meshes.
	{
		static const char* const kinds[] = { "bmsh", "qmsh", "amsh", "smsh" };
		Ogre::MeshManager& mm = Ogre::MeshManager::getSingleton();
		for (int k = 0; k < 4; ++k)
			for (int n = 0; n < 64; ++n) {
				std::string name = gScene->getName() + kinds[k] + Ogre::StringConverter::toString(n);
				if (!mm.getByName(name).isNull()) mm.remove(name);
			}
	}
	gView = new RBX::ViewNew::ViewRbxGfx(dm);
	// CRobloxWnd::doRender/updateSettings: quality comes from CRenderSettings (checkProfile default 100), shadows from shadowsEnabled.
	gView->updateSettings(CRenderSettings::singleton().getMaxShadingQuality(), CRenderSettings::singleton().getMaxMeshDetail(),
	                      RBX::shadowsEnabled, 0.0f);
	gAdorn = new RBX::AdornRbxGfx(gVisualEngine);
	// CRobloxWnd::finishAttach 0045ead0: the HUD (top menu, player list, hotbar, camera buttons) is built
	// once against the view's adorn, with the DataModel's ContentProvider as the GUI content source.
	RBX::guiContentProvider = dm->create<RBX::ContentProvider>();
	dm->buildGui(gAdorn);
	RBX::guiContentProvider = NULL;
}

// Page capture (game thumbnails): 0 skips DataModel::renderPass2d, i.e. the whole 2D HUD (top menu, hotbar, player list, camera buttons, ScreenGuis).
static bool gRender2d = true;
void setRender2d(bool on) { gRender2d = on; }

// The canvas CSS size, kept by a ResizeObserver. emscripten_get_element_css_size calls getBoundingClientRect, which forces a
// synchronous style/layout pass every frame whenever the page DOM changed: 1.3 s of main-thread time in a 10 s multiplayer
// join (CDP profile, 2026-12-08). The canvas has no border/padding, so the content box is the bounding box.
EM_JS(void, rbx_canvas_css_size, (double* w, double* h), {
	let c = Module.rbxCanvasCss;
	if (!c) {
		const el = document.querySelector('#canvas'), r = el.getBoundingClientRect();
		c = Module.rbxCanvasCss = [r.width, r.height];
		new ResizeObserver((e) => { const b = e[e.length - 1].contentRect; c[0] = b.width; c[1] = b.height; }).observe(el);
	}
	HEAPF64[w >> 3] = c[0]; HEAPF64[h >> 3] = c[1];
});

}  // namespace RBXBrowserOgre

// ---- Team Create presence (local only: nothing here is an Instance, so nothing replicates or is saved).
// The page calls rbx_tc_presence with every other editor's camera CFrame and selected parts; they are drawn in the engine's own
// passes like the old native Team Create did (mods/team-create/bridge.py): per peer, 3D selection boxes on the selected parts
// (the same 12 Adorn::box calls as RBX::Draw::selectionBox 005xxxxx, peer colour) and a wire cube with white corner ticks at
// the peer's camera; in 2D the name (Adorn::drawFont2D), an expanding ring and chat bubbles, projected with the LOCAL GCamera
// every frame. Peer CFrames are eased in world space only.
const G3D::GCamera* tcWorkspaceCamera(RBX::DataModel* dm);   // BrowserClientEntry.cpp (Workspace.h clashes with the Adorn declared by AdornRbxGfx2008.h here)
namespace {
struct TcSel { G3D::CoordinateFrame cur, tgt; G3D::Vector3 curSize, tgtSize; };
struct TcPeer {
	std::string name, chat; G3D::Color3 col; G3D::CoordinateFrame cur, tgt; double born; double chatUntil;
	std::vector<TcSel> sel;
	TcPeer() : born(0), chatUntil(0) {}
};
std::map<std::string, TcPeer> gTcPeers;
double gTcLast = 0;

void tcEase(G3D::CoordinateFrame& c, const G3D::CoordinateFrame& t, float k) {
	c.translation += (t.translation - c.translation) * k;
	for (int i = 0; i < 3; ++i) for (int j = 0; j < 3; ++j) c.rotation[i][j] += (t.rotation[i][j] - c.rotation[i][j]) * k;
	c.rotation.orthonormalize();
}
G3D::CoordinateFrame tcFrame(const float* v) {
	return G3D::CoordinateFrame(G3D::Matrix3(v[3], v[4], v[5], v[6], v[7], v[8], v[9], v[10], v[11]), G3D::Vector3(v[0], v[1], v[2]));
}
void tcStep() {   // ease every peer toward its last reported state, frame-rate independent (~90 ms time constant)
	double now = emscripten_get_now(), dt = gTcLast ? (now - gTcLast) / 1000.0 : 0.0; gTcLast = now;
	float k = 1.0f - std::exp(-(float)dt / 0.09f);
	for (std::map<std::string, TcPeer>::iterator it = gTcPeers.begin(); it != gTcPeers.end(); ++it) {
		tcEase(it->second.cur, it->second.tgt, k);
		for (size_t i = 0; i < it->second.sel.size(); ++i) { TcSel& s = it->second.sel[i]; tcEase(s.cur, s.tgt, k); s.curSize += (s.tgtSize - s.curSize) * k; }
	}
}
}  // namespace

extern "C" EMSCRIPTEN_KEEPALIVE void rbx_tc_presence(const char* text) {
	// One line per peer, tab separated: id, "r g b" (0..1), 12 camera floats, "n" then 15 floats per selected part
	// (CFrame 12 + size 3), name.
	std::map<std::string, TcPeer> next;
	std::string all(text ? text : "");
	size_t pos = 0;
	while (pos < all.size()) {
		size_t e = all.find('\n', pos); if (e == std::string::npos) e = all.size();
		std::string line = all.substr(pos, e - pos); pos = e + 1;
		std::vector<std::string> f; size_t a = 0;
		for (;;) { size_t t = line.find('\t', a); if (t == std::string::npos) { f.push_back(line.substr(a)); break; } f.push_back(line.substr(a, t - a)); a = t + 1; }
		if (f.size() < 5) continue;
		float c3[3], cam[12]; char* q = (char*)f[1].c_str();
		for (int i = 0; i < 3; ++i) c3[i] = (float)std::strtod(q, &q);
		q = (char*)f[2].c_str(); for (int i = 0; i < 12; ++i) cam[i] = (float)std::strtod(q, &q);
		TcPeer& p = next[f[0]];
		std::map<std::string, TcPeer>::iterator old = gTcPeers.find(f[0]);
		if (old != gTcPeers.end()) p = old->second; else { p.born = emscripten_get_now(); p.cur = tcFrame(cam); }
		p.name = f[4]; p.col = G3D::Color3(c3[0], c3[1], c3[2]); p.tgt = tcFrame(cam);
		q = (char*)f[3].c_str(); int n = (int)std::strtod(q, &q);
		std::vector<TcSel> sel(n > 0 ? (n > 60 ? 60 : n) : 0);
		for (size_t i = 0; i < sel.size(); ++i) {
			float v[15]; for (int k = 0; k < 15; ++k) v[k] = (float)std::strtod(q, &q);
			sel[i].tgt = tcFrame(v); sel[i].tgtSize = G3D::Vector3(v[12], v[13], v[14]);
			if (i < p.sel.size() && p.sel.size() == sel.size()) { sel[i].cur = p.sel[i].cur; sel[i].curSize = p.sel[i].curSize; } else { sel[i].cur = sel[i].tgt; sel[i].curSize = sel[i].tgtSize; }
		}
		p.sel.swap(sel);
	}
	gTcPeers.swap(next);
}

extern "C" EMSCRIPTEN_KEEPALIVE void rbx_tc_chat(const char* name, const char* text) {   // a chat line from an editor: bubble above their marker for 6 s
	for (std::map<std::string, TcPeer>::iterator it = gTcPeers.begin(); it != gTcPeers.end(); ++it)
		if (it->second.name == name) { it->second.chat = text; it->second.chatUntil = emscripten_get_now() + 6000.0; }
}

namespace RBXBrowserOgre {
static void tcRender3d(RBX::Adorn* ad) {
	if (gTcPeers.empty()) return;
	tcStep();
	const G3D::Color4 clear(0, 0, 0, 0), accent(1, 1, 1, 1);
	for (std::map<std::string, TcPeer>::iterator it = gTcPeers.begin(); it != gTcPeers.end(); ++it) {
		const TcPeer& p = it->second; const G3D::Color4 col(p.col, 1.0f);
		for (size_t i = 0; i < p.sel.size(); ++i) {   // RBX::Draw::selectionBox(part, adorn, colour): same boxes, from the peer's part CFrame and size
			ad->setObjectToWorldMatrix(p.sel[i].cur);
			G3D::Vector3 half = p.sel[i].curSize * 0.5f; const float offset = 0.15f;
			for (int ix = 0; ix < 3; ix++) {
				int iy = (ix + 1) % 3, iz = (ix + 2) % 3;
				for (int d2 = -1; d2 < 2; d2 += 2) for (int d3 = -1; d3 < 2; d3 += 2) {
					G3D::Vector3 p0, p1;
					p0[ix] = -half[ix] - offset; p0[iy] = d2 * half[iy] - offset; p0[iz] = d3 * half[iz] - offset;
					p1[ix] = half[ix] + offset;  p1[iy] = d2 * half[iy] + offset;  p1[iz] = d3 * half[iz] + offset;
					ad->box(G3D::AABox(p0, p1), col, clear);
				}
			}
		}
		ad->setObjectToWorldMatrix(p.cur);   // camera marker: wire cube (12 thin edges) + white corner ticks
		static const float E[12][6] = {{-.72f,-.72f,-.72f,.72f,-.66f,-.66f},{-.72f,.66f,-.72f,.72f,.72f,-.66f},{-.72f,-.72f,.66f,.72f,-.66f,.72f},{-.72f,.66f,.66f,.72f,.72f,.72f},
			{-.72f,-.72f,-.72f,-.66f,.72f,-.66f},{.66f,-.72f,-.72f,.72f,.72f,-.66f},{-.72f,-.72f,.66f,-.66f,.72f,.72f},{.66f,-.72f,.66f,.72f,.72f,.72f},
			{-.72f,-.72f,-.72f,-.66f,-.66f,.72f},{.66f,-.72f,-.72f,.72f,-.66f,.72f},{-.72f,.66f,-.72f,-.66f,.72f,.72f},{.66f,.66f,-.72f,.72f,.72f,.72f}};
		for (int i = 0; i < 12; ++i) ad->box(G3D::AABox(G3D::Vector3(E[i][0], E[i][1], E[i][2]), G3D::Vector3(E[i][3], E[i][4], E[i][5])), col, clear);
		const float lo = -.72f, hi = .66f, tick = .18f, cs[2] = {lo, hi};
		for (int a = 0; a < 2; ++a) for (int b = 0; b < 2; ++b) for (int c = 0; c < 2; ++c) {
			float x = cs[a], y = cs[b], z = cs[c], dx = x > 0 ? -tick : tick, dy = y > 0 ? -tick : tick, dz = z > 0 ? -tick : tick;
			G3D::Vector3 o(x, y, z), ends[3] = {G3D::Vector3(x + dx, y, z), G3D::Vector3(x, y + dy, z), G3D::Vector3(x, y, z + dz)};
			for (int k = 0; k < 3; ++k) ad->box(G3D::AABox(o.min(ends[k]), o.max(ends[k])), accent, clear);
		}
	}
	ad->setObjectToWorldMatrix(G3D::CoordinateFrame());
}

static void tcRender2d(RBX::Adorn* ad, RBX::DataModel* dm) {
	if (gTcPeers.empty()) return;
	const G3D::GCamera* camp = tcWorkspaceCamera(dm); if (!camp) return;
	const G3D::GCamera& cam = *camp;
	const int w = ad->getWidth(), h = ad->getHeight();
	const G3D::Rect2D vp = G3D::Rect2D::xywh(0, 0, (float)w, (float)h);
	const G3D::CoordinateFrame cf = cam.getCoordinateFrame();
	const G3D::Vector3 right = cf.rotation.getColumn(0) * 0.72f, up = cf.rotation.getColumn(1) * 0.72f;
	const G3D::Color4 outline(0, 0, 0, 1), white(1, 1, 1, 1), bubble(0.04f, 0.04f, 0.06f, 0.72f);
	const double now = emscripten_get_now();
	for (std::map<std::string, TcPeer>::iterator it = gTcPeers.begin(); it != gTcPeers.end(); ++it) {
		const TcPeer& p = it->second; const G3D::Vector3 pt = p.cur.translation;
		G3D::Vector3 s = cam.project(pt, vp);
		if (!std::isfinite(s.x) || !std::isfinite(s.y) || !std::isfinite(s.z) || s.z <= 0) continue;
		float phase = (float)std::fmod(now - p.born, 1600.0) / 1600.0f, span = 0;
		G3D::Vector3 axes[2] = {right, up};
		for (int a = 0; a < 2; ++a) { G3D::Vector3 e = cam.project(pt + axes[a], vp); if (std::isfinite(e.x) && std::isfinite(e.y)) span = std::max(span, std::sqrt((e.x - s.x) * (e.x - s.x) + (e.y - s.y) * (e.y - s.y))); }
		float radius = span > 0.5f ? std::max(4.0f, std::min(110.0f, span * (0.9f + phase * 1.5f))) : 18 + phase * 72;
		float th = std::max(1.0f, std::min(5.0f, radius * 0.06f)); G3D::Color4 ring(p.col, (1 - phase) * 0.7f);
		float x0 = std::max(0.0f, s.x - radius), x1 = std::min((float)w, s.x + radius), y0 = std::max(0.0f, s.y - radius), y1 = std::min((float)h, s.y + radius);
		ad->rect2d(G3D::Rect2D::xyxy(x0, y0, x1, y0 + th), ring); ad->rect2d(G3D::Rect2D::xyxy(x0, y1 - th, x1, y1), ring);
		ad->rect2d(G3D::Rect2D::xyxy(x0, y0 + th, x0 + th, y1 - th), ring); ad->rect2d(G3D::Rect2D::xyxy(x1 - th, y0 + th, x1, y1 - th), ring);
		G3D::Vector3 n = cam.project(pt + G3D::Vector3(0, 1.5f, 0), vp);
		if (!std::isfinite(n.x) || !std::isfinite(n.y)) continue;
		float nx = std::max(15.0f, std::min((float)w - 15, n.x)), ny = std::max(20.0f, std::min((float)h - 10, n.y));
		ad->drawFont2D(p.name, G3D::Vector2(nx, ny), 12, G3D::Color4(p.col, 1.0f), outline, RBX::Adorn::XALIGN_CENTER, RBX::Adorn::YALIGN_BOTTOM, RBX::Adorn::PROPORTIONAL_SPACING);
		if (now < p.chatUntil) {
			float bw = std::max(56.0f, std::min(280.0f, p.chat.size() * 7.0f + 16)), bh = 22;
			float bx = std::max(4.0f, std::min((float)w - bw - 4, s.x - bw / 2)), by = std::max(4.0f, ny - 32);
			ad->rect2d(G3D::Rect2D::xyxy(bx, by, bx + bw, by + bh), bubble);
			ad->drawFont2D(p.chat, G3D::Vector2(bx + 8, by + 4), 12, white, outline, RBX::Adorn::XALIGN_RIGHT, RBX::Adorn::YALIGN_TOP, RBX::Adorn::PROPORTIONAL_SPACING);
		}
	}
}
}  // namespace RBXBrowserOgre

namespace RBXBrowserOgre {
void renderFrame() {
	if (!gWindow || !gCamera || !gVisualEngine || !gView || !gAdorn) return;
	double w = 0, h = 0;
	rbx_canvas_css_size(&w, &h);
	if (w > 1.0 && h > 1.0 && (unsigned(w) != gWindow->getWidth() || unsigned(h) != gWindow->getHeight())) {
		gWindow->resize(unsigned(w), unsigned(h));
		gCamera->setAspectRatio(static_cast<Ogre::Real>(w / h));
	}
	// CRobloxWnd::draw 0045e6c0: the GUI content provider is the DataModel's for the duration of the frame.
	boost::shared_ptr<RBX::DataModel> dm = gDataModel.lock();
	RBX::guiContentProvider = dm ? dm->create<RBX::ContentProvider>() : NULL;
	if (dm) {
		if (gRender2d) dm->renderPass2d(gAdorn, &gMetric);
		tcRender2d(gAdorn, dm.get());   // Team Create peers: name, ring, chat (after the Workspace's own 2D)
		dm->renderPass3dAdorn(gAdorn);
		tcRender3d(gAdorn);   // Team Create peers: selection boxes + camera cubes, at the end of the Workspace 3D adorn pass
	}
	gAdorn->prepareRenderPass();
	gView->render(reinterpret_cast<G3D::RenderDevice*>(gVisualEngine));
	gAdorn->finishRenderPass();
	RBX::guiContentProvider = NULL;
	gWindow->swapBuffers(false);
}

} // namespace RBXBrowserOgre

// Page settings panel -> the real CRenderSettings setters (Bevels/Shadow/quality properties of settings().Rendering).
// id 0 Shadow (1 On, 2 Off), 1 Bevels (1 On, 2 Off), 2 quality 1..100 (min = max shading quality and mesh detail).
// Shadow/Bevels are read when brick meshes are built, so the page applies them before the first place loads.
extern "C" EMSCRIPTEN_KEEPALIVE void rbx_set_render2d(int on) { RBXBrowserOgre::setRender2d(on != 0); }

// Studs toggle (Settings > General): TextureProxy/MegaTextureProxy::resolve reuse the
// Ogre singleton textures "TextureAtlas" / "*shadeTex" / surfaces filename forever, so
// overwriting the MEMFS PNGs alone never shows. Removing the cached names forces the
// next view (in-page place reload) to re-read the current MEMFS files. Old materials
// keep their SharedPtr alive until the view is rebuilt, so this is safe mid-session.
extern "C" EMSCRIPTEN_KEEPALIVE void rbx_reload_surface_textures() {
	if (!Ogre::TextureManager::getSingletonPtr()) return;
	Ogre::TextureManager& tm = Ogre::TextureManager::getSingleton();
	std::vector<Ogre::String> names;
	Ogre::ResourceManager::ResourceMapIterator it = tm.getResourceIterator();
	while (it.hasMoreElements()) {
		Ogre::ResourcePtr r = it.getNext();
		const Ogre::String& n = r->getName();
		std::string low = n;
		for (size_t i = 0; i < low.size(); ++i) low[i] = (char)tolower((unsigned char)low[i]);
		if (n == "TextureAtlas" || low.find("shadetex") != std::string::npos || low.find("surfaces") != std::string::npos)
			names.push_back(n);
	}
	for (size_t i = 0; i < names.size(); ++i) tm.remove(names[i]);
}

extern "C" EMSCRIPTEN_KEEPALIVE void rbx_set_render_option(int id, int value) {
	CRenderSettings& s = CRenderSettings::singleton();
	if (id == 0) {
		s.setShadowMode(value == 2 ? CRenderSettings::ShadowModeOff : CRenderSettings::ShadowModeOn);
		RBX::shadowsEnabled = (value != 2);   // CRobloxWnd::doRender: Off clears shadowsEnabled
	} else if (id == 1) {
		s.setBevelMode(value == 2 ? CRenderSettings::BevelModeOff : CRenderSettings::BevelModeOn);
		RBX::ViewNew::useBevels = (value != 2);
	} else if (id == 2) {
		float q = float(value < 1 ? 1 : value > 100 ? 100 : value);
		s.setMaxShadingQuality(q); s.setMinShadingQuality(q); s.setMaxMeshDetail(q); s.setMinMeshDetail(q);
		if (gView) gView->updateSettings(q, q, RBX::shadowsEnabled, 0.0f);
	}
}
