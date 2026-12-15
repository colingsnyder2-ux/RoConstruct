// Browser platform replacements for MSVC intrinsics, Boost once_flag ABI, timers, threads, assets, and XML tags.
#include <emscripten.h>
#include <set>
#include <iterator>
#include <fstream>
#include <boost/function.hpp>
#include <G3D/System.h>
#include <cstdlib>
#include <cmath>
#include <dirent.h>
#include <sys/stat.h>
#include <strings.h>
#include <istream>
#include <map>
#include <string>
#include "util/ContentProvider.h"
#include "util/Guid.h"
#include "util/Log.h"
#include "util/Name.h"
#include "util/Sound.h"
#include "util/TextureId.h"
#include "util/boost.hpp"
#include "reflection/type.h"
#include "v8datamodel/GlobalSettings.h"
#include "v8datamodel/PVInstance.h"
#include "v8datamodel/FaceInstance.h"
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/ClickDetector.h"
#include "v8datamodel/Stats.h"
#include "v8datamodel/Tool.h"
#include "v8datamodel/UserController.h"
#include "v8datamodel/MouseCommand.h"
#include "v8datamodel/DataModel.h"
#include "util/UserInputBase.h"
#include <cstddef>
#include "v8datamodel/Workspace.h"
#include "v8datamodel/Camera.h"
#include "humanoid/Humanoid2008.h"
#include "Network/Players.h"
#include "v8tree/Service.h"
#include "v8world/SpatialHash.h"
#include "AppDraw/HitTest.h"
#include "script/Script.h"
#include <cstdio>
#include <cstring>
#include <sys/stat.h>
#include <G3D/GImage.h>
#include <G3D/Ray.h>

extern "C" {
unsigned char* stbi_load(char const* filename, int* x, int* y, int* comp, int req_comp);
void stbi_image_free(void* retval_from_stbi_load);
}

// MSVC CRT rand/srand (msvcr80 rand.c): per-thread holdrand = holdrand * 214013 + 2531011, result bits 16..30.
// Replaces the wasm libc LCG so the 2008 code sees the RAND_MAX 0x7fff range it was written for (MsvcCrtRand.h).
static thread_local unsigned int sHoldRand = 1;
extern "C" void srand(unsigned int seed) { sHoldRand = seed; }
extern "C" int rand(void) { return (int)(((sHoldRand = sHoldRand * 214013u + 2531011u) >> 16) & 0x7fff); }

extern "C" G3D::Ray _ZNK3G3D3Ray4unitEv(const G3D::Ray* self) {
	return self->unit();
}
namespace G3D {
bool fileExists(const std::string& filename) {
	struct stat st;
	return ::stat(filename.c_str(), &st) == 0;
}

GImage::GImage(const std::string& filename, Format) : _byte(0), width(0), height(0), channels(0) {
	int w = 0, h = 0, comp = 0;
	unsigned char* data = stbi_load(filename.c_str(), &w, &h, &comp, 0);
	if (!data) {
		std::string alt = filename;
		for (size_t i = 0; i < alt.size(); ++i) if (alt[i] == '\\') alt[i] = '/';
		data = stbi_load(alt.c_str(), &w, &h, &comp, 0);
	}
	if (!data || w <= 0 || h <= 0) {
		throw Error("Unable to load image", filename);
	}
	int outCh = (comp == 4) ? 4 : 3;
	width = w; height = h; channels = outCh;
	size_t nbytes = (size_t)w * (size_t)h * (size_t)outCh;
	_byte = (uint8*)std::malloc(nbytes);
	if (comp == outCh) {
		std::memcpy(_byte, data, nbytes);
	} else {
		for (int i = 0; i < w * h; ++i) {
			unsigned char r = data[i * comp];
			unsigned char g = (comp >= 2) ? data[i * comp + 1] : r;
			unsigned char b = (comp >= 3) ? data[i * comp + 2] : r;
			_byte[i * 3 + 0] = r; _byte[i * 3 + 1] = g; _byte[i * 3 + 2] = b;
		}
	}
	stbi_image_free(data);
}

GImage::GImage(int w, int h, int c) : _byte(0), width(0), height(0), channels(c) {
	resize(w, h, c);
}

GImage::~GImage() {
	if (_byte) std::free(_byte);
	_byte = 0;
}

void GImage::resize(int w, int h, int c) {
	if (_byte) std::free(_byte);
	width = w; height = h; channels = c;
	size_t n = (size_t)w * (size_t)h * (size_t)c;
	_byte = n ? (uint8*)std::calloc(1, n) : 0;
}

GImage::Format GImage::resolveFormat(const std::string& filename) {
	if (filename.size() >= 4) {
		std::string ext = filename.substr(filename.size() - 4);
		for (size_t i = 0; i < ext.size(); ++i) if (ext[i] >= 'A' && ext[i] <= 'Z') ext[i] += 32;
		if (ext == ".png") return PNG;
		if (ext == ".jpg") return JPEG;
		if (ext == ".bmp") return BMP;
		if (ext == ".tga") return TGA;
	}
	return PNG;
}
} // namespace G3D

// The 2008 client opened content paths on NTFS, which ignores case ("Fonts\\safechat.xml" is content/fonts/
// safechat.xml). MEMFS is case-sensitive, so each component is matched case-insensitively against the directory.
// Content is a file: a directory ("textures\\" with an empty name) does not open as content on Windows either.
static bool isContentFile(const std::string& path) {
	struct stat info;
	return stat(path.c_str(), &info) == 0 && S_ISREG(info.st_mode);
}

static std::string resolveNoCase(const std::string& root, const std::string& rel) {
	std::string path = root;
	size_t start = 0;
	while (start <= rel.size()) {
		size_t end = rel.find('/', start);
		if (end == std::string::npos) end = rel.size();
		std::string part = rel.substr(start, end - start);
		start = end + 1;
		if (part.empty()) continue;
		std::string next = path + "/" + part;
		if (!G3D::fileExists(next)) {
			DIR* dir = opendir(path.c_str());
			if (!dir) return "";
			bool found = false;
			while (dirent* entry = readdir(dir)) {
				if (strcasecmp(entry->d_name, part.c_str()) == 0) { next = path + "/" + entry->d_name; found = true; break; }
			}
			closedir(dir);
			if (!found) return "";
		}
		path = next;
	}
	return isContentFile(path) ? path : "";
}

// http://www.roblox.com/asset/?id=N (also ?version=V&id=N, any case): the browser has no roblox.com, so index.html fetches
// assets/N next to itself into /shareddata/assets/N (stage_place_assets.py), the file rbxasset://../../../shareddata/assets/N names.
static std::string webAssetPath(const std::string& s) {
	std::string lower(s);
	for (size_t i = 0; i < lower.size(); ++i) lower[i] = (char)tolower((unsigned char)lower[i]);
	if (lower.compare(0, 13, "rbxassetid://") == 0) {
		size_t end = 13;
		while (end < s.size() && isdigit((unsigned char)s[end])) ++end;
		if (end == 13 || end != s.size()) return std::string();
		return "/shareddata/assets/" + s.substr(13, end - 13);
	}
	size_t asset = lower.find("/asset");
	size_t id = asset == std::string::npos ? asset : lower.find("id=", asset);
	if (lower.compare(0, 4, "http") != 0 || id == std::string::npos) return std::string();
	size_t end = id + 3;
	while (end < s.size() && isdigit((unsigned char)s[end])) ++end;
	return end == id + 3 ? std::string() : "/shareddata/assets/" + s.substr(id + 3, end - id - 3);
}

std::string makeAssetPath(const char* rel) {
	std::string s = rel ? rel : "";
	for (size_t i = 0; i < s.size(); ++i) if (s[i] == '\\') s[i] = '/';
	std::string web = webAssetPath(s);
	if (!web.empty()) return web;
	std::string found = resolveNoCase("/content", s);
	if (!found.empty()) return found;
	size_t slash = s.find_last_of('/');
	std::string base = (slash == std::string::npos) ? s : s.substr(slash + 1);
	if (isContentFile("/assets/" + base)) return "/assets/" + base;
	return "/content/" + s;
}

// makeAssetPath + isContentFile for a content id path, "" when it is no content file. Decal::getMaterial asks
// ContentProvider::requestContentFile for its texture every frame, and each lookup walked MEMFS with several
// stat/readdir calls (~5% of a frame). Content files are preloaded and never removed, so a found file is
// remembered; misses are looked up again every time (content registered later still resolves).
// Assets that scripts ask for at run time (InsertService:LoadAsset, Decal.Texture / Sound.SoundId set by a script, ids inside
// inserted models) were not in index.html's pre-scan of the place. Fetch assets/N, then serve.py's rbxasset/N, with a sync XHR
// (main thread; binary through the x-user-defined charset) into /shareddata/assets/N. Never fetches in node (the gate).
EM_JS(int, rbx_fetch_asset, (const char* id, const char* dir), {
	if (typeof XMLHttpRequest === 'undefined') return 0;
	const n = UTF8ToString(id), d = UTF8ToString(dir);   // d: "assets" (asset ids) or "scripts" (N.lua linked scripts)
	const urls = d === 'novetus' ? ['novetus-shared/' + n.split('/').map(encodeURIComponent).join('/')]
		: (d === 'scripts' ? ['scripts/' + n] : ['assets/' + n, 'rbxasset/' + n]);
	for (const url of urls) {
		try {
			const x = new XMLHttpRequest();
			x.open('GET', url, false);
			x.overrideMimeType('text/plain; charset=x-user-defined');
			x.send(null);
			if (x.status !== 200) continue;
			const t = x.responseText, b = new Uint8Array(t.length);
			for (let i = 0; i < t.length; ++i) b[i] = t.charCodeAt(i) & 0xff;
			const dest = '/shareddata/' + (d === 'novetus' ? n : d + '/' + n);
			FS.mkdirTree(dest.slice(0, dest.lastIndexOf('/')));
			FS.writeFile(dest, b);
			return 1;
		} catch (e) {}
	}
	return 0;
});

// File a content path names that is fetched on demand: ids "assets" (http asset url or shareddata/assets/N) and "scripts"
// (shareddata/scripts/N.lua). dir/file empty when the path is neither.
static bool contentFetchName(const std::string& raw, std::string& dir, std::string& file) {
	std::string original = raw;
	for (size_t i = 0; i < original.size(); ++i) if (original[i] == '\\') original[i] = '/';
	std::string s = original;
	for (size_t i = 0; i < s.size(); ++i) s[i] = (char)tolower((unsigned char)s[i]);
	std::string web = webAssetPath(raw);
	if (!web.empty()) { dir = "assets"; file = web.substr(strlen("/shareddata/assets/")); return true; }
	static const char* const kinds[2][2] = {{"shareddata/assets/", ""}, {"shareddata/scripts/", ".lua"}};
	for (int k = 0; k < 2; ++k) {
		size_t at = s.find(kinds[k][0]);
		if (at == std::string::npos) continue;
		size_t b = at + strlen(kinds[k][0]), e = b;
		while (e < s.size() && isdigit((unsigned char)s[e])) ++e;
		if (e == b || s.compare(e, std::string::npos, kinds[k][1]) != 0) continue;
		dir = k ? "scripts" : "assets";
		file = s.substr(b, e - b) + kinds[k][1];
		return true;
	}
	// Novetus places also name meshes, textures, sounds and linked files under
	// named shareddata folders. Preserve their case, but never allow traversal.
	size_t at = s.find("shareddata/");
	if (at != std::string::npos) {
		std::string rel = original.substr(at + strlen("shareddata/"));
		if (rel.empty() || rel[0] == '/' || rel.find(':') != std::string::npos) return false;
		size_t pos = 0;
		while (pos <= rel.size()) {
			size_t end = rel.find('/', pos);
			if (end == std::string::npos) end = rel.size();
			std::string component = rel.substr(pos, end - pos);
			if (component.empty() || component == "." || component == "..") return false;
			if (end == rel.size()) break;
			pos = end + 1;
		}
		dir = "novetus";
		file = rel;
		return true;
	}
	return false;
}

static std::string resolveContentFile(const std::string& raw) {
	static std::map<std::string, std::string> found;
	static std::set<std::string> missed;   // ids that 404ed: not asked for again every frame
	static std::map<std::string, double> softMiss;   // paths no file backs, re-walked at most once a second (MEMFS stat walks ~5% of a phone frame)
	std::map<std::string, std::string>::const_iterator it = found.find(raw);
	if (it != found.end()) return it->second;
	double now = emscripten_get_now();
	std::map<std::string, double>::iterator sm = softMiss.find(raw);
	if (sm != softMiss.end() && now - sm->second < 1000.0) return std::string();
	std::string resolved = makeAssetPath(raw.c_str());
	if (!isContentFile(resolved)) {
		std::string dir, id;
		if (!contentFetchName(raw, dir, id) || missed.count(dir + id)) { softMiss[raw] = now; return std::string(); }
		if (!rbx_fetch_asset(id.c_str(), dir.c_str())) { missed.insert(dir + id); return std::string(); }
		resolved = makeAssetPath(raw.c_str());
		if (!isContentFile(resolved)) return std::string();
	}
	found[raw] = resolved;
	return resolved;
}

// Link-name binding, not a body: Decal::getMaterial (ViewNewSurfaceMaterial2008.cpp, Fn_004ebe70.cpp) still names
// the 00551730 call by its old placeholder createPartMaterial(); ViewNewPartMaterial.cpp records that 00551730 is
// RBX::RenderBase::createMaterial (AppUnit550AggregateChunk.cpp).
namespace RBX { namespace RenderBase { class MaterialBase; MaterialBase* createMaterial(); } }
RBX::RenderBase::MaterialBase* createPartMaterial() { return RBX::RenderBase::createMaterial(); }

// Link-name binding, not a body: ScriptContext (script/ScriptContext.h; resume 005aeb80 and the 005afb7f / 005b02ff
// error paths) still names the 0061c790 call by its old placeholder Lua::LuaArguments(lua_State*, int);
// LuaBridge2008Atomic.cpp holds 0061c790 as RBX::Lua::tostringOrEmpty. Unbound, every Lua script error aborted.
struct lua_State;
namespace RBX { namespace Lua {
const char* tostringOrEmpty(lua_State* L, int index);
const char* LuaArguments(lua_State* thread, int index) { return tostringOrEmpty(thread, index); }
} }

// Link-name bindings for the two unnamed calls in DataModel::renderPass2d 0057a1b0 (DataModelRenderPass2d.cpp),
// identified from their bodies (AutoRecover_0045de20.cpp, AutoRecover_005a38f0.cpp) and CRobloxWnd::doRender:
//   0045de20(dataModel): ServiceProvider::create<ControllerService>; the caller reads hardwareDevice at +0x130.
//   005a38f0(workspace, adorn): hardwareDevice->setCursorId(adorn, currentCommand(+0x3b0)->getCursorId()) (slot 14
//   returns the 0x20-byte TextureId; UserInputBase slot 7 is setCursorId).
// renderPass2d's +0x130 is the MSVC x86 layout; wasm32 places hardwareDevice elsewhere, so the returned address is
// shifted so that its +0x130 is the real member (offset read through the header's layout friend).
struct NativeUserControllerLayout {
	static const size_t hardwareDevice = offsetof(RBX::ControllerService, hardwareDevice);
};
extern "C" int fn_0045de20(void* dataModel, int) {
	RBX::ControllerService* service =
		RBX::ServiceProvider::create<RBX::ControllerService>(static_cast<RBX::DataModel*>(dataModel));
	return service ? (int)(reinterpret_cast<char*>(service) + NativeUserControllerLayout::hardwareDevice - 0x130) : 0;
}
extern "C" void fn_005a38f0(void* workspace, int, int adorn) {
	RBX::Workspace* self = static_cast<RBX::Workspace*>(workspace);
	if (RBX::UserInputBase* input = RBX::ServiceProvider::create<RBX::ControllerService>(self)->getHardwareDevice())
		input->setCursorId(reinterpret_cast<RBX::Adorn*>(adorn), self->getCurrentMouseCommand()->getCursorId());
}

namespace RBX {
namespace LDraw2Lua {
std::string originalAssetFolder() { return "/content/"; }
std::string resolveMapPath(const char* path) { return makeAssetPath(path); }
} } // namespace RBX::LDraw2Lua

extern "C" void _ZN3RBX15ContentProvider18requestContentFileERKNS_9ContentIdEPNS0_6StatusERNSt3__212basic_stringIcNS6_11char_traitsIcEENS6_9allocatorIcEEEE(
	void*, const RBX::ContentId& id, int* status, std::string& outFile) {
	std::string raw = id.c_str() ? id.c_str() : "";
	if (raw.compare(0, 11, "rbxasset://") == 0) raw = raw.substr(11);
	std::string resolved = raw.empty() ? std::string() : resolveContentFile(raw);
	if (!resolved.empty()) {
		outFile = resolved;
		if (status) *status = 1; // Succeeded
	} else {
		outFile.clear();
		if (status) *status = 0; // Failed / NotFound
	}
}

extern "C" void _ReadWriteBarrier() {
	__atomic_thread_fence(__ATOMIC_SEQ_CST);
}

bool g_flag_00974e61 = false;
extern "C" int fn_00574fe0(void*) { return 0; }
extern "C" void fn_00507d20(void* p) { std::free(p); }
extern "C" void* fn_00577690() {
	static char state[24] = {};
	return state;
}

void alignedFree(void* ptr) {
	std::free(ptr);
}

namespace G3D {
void System::init() {
	// Browser Wasm replacement: avoid G3DSystem.cpp Linux popen("uname -a") / /proc/cpuinfo crash.
}
} // namespace G3D

namespace boost {
void call_once(void (*func)(), long& flag) {
	if (!__atomic_exchange_n(&flag, 1L, __ATOMIC_ACQ_REL)) {
		if (func) func();
	}
}
} // namespace boost

namespace RBX {
double getRealTime() {
	return emscripten_get_now() * 0.001;
}

void makeGuidString(std::string& out) {
	Guid::generateGUID(out);
}

boost::function0<void> background_function(const boost::function0<void>& fn, const char*, int) {
	return fn;
}

std::string findAsset(ContentId id) {
	std::string raw = id.c_str() ? id.c_str() : "";
	if (raw.compare(0, 11, "rbxasset://") == 0) raw = raw.substr(11);
	else if (raw.compare(0, 10, "content://") == 0) raw = raw.substr(10);
	if (raw.empty()) return std::string();
	return resolveContentFile(raw);
}

std::string findHashFile(ContentId) {
	return std::string();
}

ContentId registerImageContent(std::istream& stream, const Name& mimeType) {
	return ContentProvider::registerContent(stream, mimeType);
}

ILogProvider* Log::provider = 0;

void Log::writeEntry(Severity, const char* message) {
	if (message) std::fprintf(stderr, "[RBX::Log] %s\n", message);
}

worker_thread::worker_thread(const boost::function0<work_result>&, const char*)
	: _data(new data()), thread() {
	// shortcut: single-threaded Wasm; upgrade to pthread/WebWorker pool when threaded Wasm is enabled.
}

worker_thread::~worker_thread() {
	join();
}

void worker_thread::wake() {}

void worker_thread::join() {
	if (_data) _data->endRequest = true;
}

boost::shared_ptr<GlobalSettings> GlobalSettings::singleton() {
	static GlobalSettings instance;
	return boost::shared_ptr<GlobalSettings>(&instance, [](GlobalSettings*){});
}

// KernelData has 5 G3D::Array fields (5 * 12 = 60 bytes on wasm32); default-init is all-zero.
extern "C" void* _ZN3RBX10KernelDataC1Ev(void* self) {
	if (self) std::memset(self, 0, 60);
	return self;
}
// Wasm C++ ABI constructors return `this`; declaring it void made the call sites' signature mismatch (blocked -O2).
extern "C" void* _ZN3RBX19CanAggregateChangedC1ERKS0_(unsigned char* dst, const unsigned char* src) {
	if (dst && src) *dst = *src;
	return dst;
}
// Player::loadCharacterAppearance: PlayerAppearanceBrowserCompat.cpp (real 00495380 body).

// Key virtuals so Itanium C++ ABI emits vtable + typeinfo for dynamic_cast across Workspace/ModelInstance/PVInstance.
PVInstance::~PVInstance() {}
NormalId FaceInstance::getFace() const { return face; }
bool PartInstance::askSetParent(const Instance*) const { return true; }
bool ModelInstance::askSetParent(const Instance*) const { return true; }
extern "C" bool _ZNK3RBX6Script12askSetParentEPKNS_8InstanceE(const void*, const void*) { return true; }
extern "C" bool _ZNK3RBX9Explosion12askSetParentEPKNS_8InstanceE(const void*, const void*) { return true; }
extern "C" bool _ZNK3RBX7GuiRoot12askSetParentEPKNS_8InstanceE(const void*, const void*) { return true; }
extern "C" void* _ZN3RBX9Profiling4MarkC1ERNS0_12CodeProfilerEb(void* self, void*, bool) { return self; }
extern "C" void* _ZN3RBX9Profiling4MarkD1Ev(void* self) { return self; }
void ControllerService::setHardwareDevice(UserInputBase* device) { hardwareDevice = device; }
// 005cb530 PlayerController::onEvent(const RunService*, Heartbeat): the server-exact mined source
// src/2008-06/005cb530.cpp (score 0) restated against the native headers. Its placeholder names map to the decoded
// flow in UserController.cpp: NavKeys = util/MovementKeys.h (getMovementKeys 005ce960, same nine bytes),
// Humanoid::fromInstance = modelIsCharacter 005d9a20, Camera::getMovementFlag = isFirstPersonCamera 005ccb00,
// Humanoid::setMovementFlag = setStrafe 005dc230. The MovementKeys float getters are 005ca3e0 (left/right arrow),
// 005ca400 (w/s) and 005ca3c0 (a/d): 1.0, else -1.0 (constant 0081c3b8), else 0. Pan rate 1.8 is 008378c0.
namespace {
inline float keyAxis(bool positive, bool negative) { return positive ? 1.0f : (negative ? -1.0f : 0.0f); }
// BROWSER DEVIATION (mobile touch stick): rbx_set_move_vector. While gMoveMagnitude > 0 the controller walks
// along the camera-relative (x right, z forward) direction instead of reading the movement keys; 0 releases
// control back to the keys. 2008 has no WalkSpeed property: RunningBase/Freefall speed is
// |Humanoid::walkDirection| * 16 (HumanoidState::computeWalkVelocity), and setWalkDirection 005dbf80 stores a
// unit vector, so the magnitude is applied to the stored field afterwards.
float gMoveX = 0.0f, gMoveZ = 0.0f, gMoveMagnitude = 0.0f;
}
} // namespace RBX (reopened below)
// Friend hook declared by humanoid/Humanoid2008.h (layout asserts); this TU is its only definition in the link.
struct NativeHumanoid2008Layout {
	static void setScaledWalkDirection(RBX::Humanoid* humanoid, const G3D::Vector3& unit, float magnitude) {
		const G3D::Vector3 scaled = unit * magnitude;
		if (humanoid->walkDirection == scaled) return;
		humanoid->setWalkDirection(unit);        // walkMode = DIRECTION_MOVE + property change
		humanoid->walkDirection = scaled;
	}
};
extern "C" EMSCRIPTEN_KEEPALIVE void rbx_set_move_vector(float x, float z, float magnitude) {
	using namespace RBX;
	if (!(magnitude > 0.0f) || !std::isfinite(x + z + magnitude)) { gMoveMagnitude = 0.0f; return; }
	const float len = std::sqrt(x * x + z * z);
	if (len < 1e-6f) { gMoveMagnitude = 0.0f; return; }
	gMoveX = x / len; gMoveZ = z / len;
	gMoveMagnitude = magnitude > 1.0f ? 1.0f : magnitude;
}
namespace RBX {
void PlayerController::onEvent(const RunService*, Heartbeat event) {
	const UserInputBase* hardware = getHardwareDevice();
	Humanoid* humanoid = NULL;
	const PVInstance* controlled = controlledInstance.lock().get();
	ModelInstance* character = Network::Players::findLocalCharacter(controlled);
	if (controlled == character)
		humanoid = Humanoid::modelIsCharacter(character);
	Workspace* workspace = Workspace::findWorkspace(character);
	if (hardware && humanoid && workspace) {
		Camera* camera = workspace->getCamera();
		MovementKeys keys;
		hardware->getMovementKeys(keys);
		if (gMoveMagnitude > 0.0f) {   // touch stick (rbx_set_move_vector) overrides the walk keys
			stepsRotating = 0;
			G3D::Vector3 forward = camera->getCameraCoordinateFrame().lookVector();
			forward.y = 0.0f;
			forward.unitize(0.000001f);
			G3D::Vector3 walk = G3D::Vector3(forward.x, 0.0f, forward.z) * gMoveZ
			                  + G3D::Vector3(-forward.z, 0.0f, forward.x) * gMoveX;
			if (walk.squaredLength() > 1e-12f) {
				NativeHumanoid2008Layout::setScaledWalkDirection(humanoid, walk.direction(), gMoveMagnitude);
				humanoid->setStrafe(camera->isFirstPersonCamera());
			}
		} else if (keys.up || keys.down || keys.left || keys.right) {
			if (keys.left || keys.right) {
				camera->panRadians(keyAxis(keys.left, keys.right) * event.step * 1.8f);
				++stepsRotating;
			} else {
				stepsRotating = 0;
			}
			float amount = keys.up ? 1.0f : (keys.down ? -1.0f : 0.0f);
			G3D::Vector3 forward = camera->getCameraCoordinateFrame().lookVector();
			forward.y = 0.0f;
			forward.unitize(0.000001f);
			humanoid->setWalkDirection(G3D::Vector3(forward.x, 0.0f, forward.z) * amount);
		} else if (keys.w || keys.s || keys.a || keys.d) {
			float forwardAmount = keyAxis(keys.w, keys.s);
			float leftAmount = keyAxis(keys.a, keys.d);
			G3D::Vector3 forward = camera->getCameraCoordinateFrame().lookVector();
			forward.y = 0.0f;
			forward.unitize(0.000001f);
			G3D::Vector3 walk = G3D::Vector3(forward.x, 0.0f, forward.z) * forwardAmount;
			walk += G3D::Vector3(forward.z, 0.0f, -forward.x) * leftAmount;
			if (walk.squaredLength() > 1.0f)
				walk.unitize(0.000001f);
			humanoid->setWalkDirection(walk);
			humanoid->setStrafe(camera->isFirstPersonCamera());
		} else {
			humanoid->setWalkDirection(G3D::Vector3::zero());
		}
		if (keys.space) {
			humanoid->setSit(false);
			humanoid->setJump(true);
		}
		hardware->ctrlKeyDown();   // the target's trailing call; result unused
	}
}
void IScriptOwner::runScript(Script*, ScriptContext*) {}
void IScriptOwner::releaseScript(Script*) {}

void IPipelined::putInPipeline(IStage* stage) { currentStage = stage; }
void IPipelined::putInStage(IStage* stage) { currentStage = stage; }

extern "C" {
void _ZN3RBX9Primitive10insertEdgeEPNS_4EdgeE(void*);
void _ZN3RBX9Primitive10removeEdgeEPNS_4EdgeE(void*);
}
void insertEdgeIntoPrimitives(Edge* e) {
	if (!e) return;
	void* p0 = *reinterpret_cast<void**>(reinterpret_cast<char*>(e) + 0x0c);
	if (p0) _ZN3RBX9Primitive10insertEdgeEPNS_4EdgeE(e);
}
void removeEdgeFromPrimitives(Edge* e) {
	if (!e) return;
	char* eb = reinterpret_cast<char*>(e);
	char* p0 = *reinterpret_cast<char**>(eb + 0x0c);
	char* p1 = *reinterpret_cast<char**>(eb + 0x10);
	int idx0 = *reinterpret_cast<int*>(eb + 0x14);
	if (p0) {
		char* c0 = *reinterpret_cast<char**>(p0 + 0x5c);
		if (c0) { *(c0 + 0x14) = 1; char* a0 = *reinterpret_cast<char**>(c0 + 0x24); if (a0) *(a0 + 0x14) = 1; }
		if (p1) {
			char* c1 = *reinterpret_cast<char**>(p1 + 0x5c);
			if (c1) { *(c1 + 0x14) = 1; char* a1 = *reinterpret_cast<char**>(c1 + 0x24); if (a1) *(a1 + 0x14) = 1; }
		}
		if (idx0 >= 0) _ZN3RBX9Primitive10removeEdgeEPNS_4EdgeE(e);
	}
}

// Browser ContentProvider lifecycle: no Win32 disk cache or background thread in single-threaded Wasm.
ContentProvider::ContentProvider() {
	setName("ContentProvider");
}
ContentProvider::~ContentProvider() {}

boost::shared_ptr<const std::string> getBrowserEmbeddedContent(const ContentId& id);

extern "C" boost::shared_ptr<const std::string>* __fastcall fn_00562730(
	ContentProvider*, int, boost::shared_ptr<const std::string>* result, const ContentId& id) {
	boost::shared_ptr<const std::string> data = getBrowserEmbeddedContent(id);
	if (!data) {
		// Not XML-embedded: a content file (Script.LinkedSource rbxasset://../../../shareddata/scripts/N.lua, loaded from
		// /shareddata or fetched on demand by findAsset). Without this every linked tool script ran with empty source.
		std::string path = findAsset(id);
		if (!path.empty()) {
			std::ifstream file(path.c_str(), std::ios::in | std::ios::binary);
			if (file) data.reset(new std::string((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>()));
		}
	}
	if (result) new (result) boost::shared_ptr<const std::string>(data);
	return result;
}

const PartInstance* Tool::getHandleConst() const {
	return dynamic_cast<const PartInstance*>(findFirstChildByName("Handle"));
}

bool queryClickDetectors(PartInstance* part, float distance, bool fire) {
	if (!part) return false;
	// BROWSER DEVIATION: use ClickDetector::click, which toggles the streaming
	// property and notifies the server. Calling its setter directly only fires
	// locally and never replicates the click.
	for (Instance* inst = part; inst && !dynamic_cast<Workspace*>(inst); inst = inst->getParent()) {
		if (ClickDetector* cd = inst->findFirstChildOfType<ClickDetector>()) {
			if (distance < ClickDetector::prop_MaxActivationDistance.getValue(cd)) {
				if (fire) cd->click(part, distance);
				return true;
			}
		}
	}
	return false;
}

extern "C" {
void _ZN3RBX11SpatialHash24getPrimitivesAtAllLevelsERKNS_12Vector3int32ERN3G3D5ArrayIPNS_9PrimitiveEEE(void*, const void*, void*);
bool _ZN3RBX11SpatialHash11getNextGridERNS_12Vector3int32ERKN3G3D3RayEf(void*, void*, const void*, float);
void _ZN3RBX11SpatialHash26onPrimitivesExtentsChangedERKN3G3D5ArrayIPNS_9PrimitiveEEE(void*, const void*);
void _ZN3RBX11SpatialHash11destroyNodeEPNS_11SpatialNodeE(void*, void*);
void _ZN3RBX11SpatialHash23releaseUnsharedContactsEPNS_9PrimitiveE(void*, void*);
}

void SpatialHash::onPrimitiveRemoved(Primitive* p) {
	if (!p) return;
	void** nodesHead = reinterpret_cast<void**>(reinterpret_cast<char*>(p) + 0x64);
	while (*nodesHead) {
		_ZN3RBX11SpatialHash11destroyNodeEPNS_11SpatialNodeE(this, *nodesHead);
	}
	_ZN3RBX11SpatialHash23releaseUnsharedContactsEPNS_9PrimitiveE(this, p);
}
void SpatialHash::getPrimitivesInGrid(const Vector3int32& grid, G3D::Array<Primitive*>& out) {
	_ZN3RBX11SpatialHash24getPrimitivesAtAllLevelsERKNS_12Vector3int32ERN3G3D5ArrayIPNS_9PrimitiveEEE(this, &grid, &out);
}

extern "C" void _ZN3RBX11SpatialHash19getPrimitivesInGridERKN3G3D12Vector3int32ERNS1_5ArrayIPNS_9PrimitiveEEE(void* self, const void* grid, void* out) {
	_ZN3RBX11SpatialHash24getPrimitivesAtAllLevelsERKNS_12Vector3int32ERN3G3D5ArrayIPNS_9PrimitiveEEE(self, grid, out);
}
extern "C" bool _ZN3RBX11SpatialHash11getNextGridERN3G3D12Vector3int32ERKNS1_3RayEf(void* self, void* grid, const void* ray, float maxDist) {
	return _ZN3RBX11SpatialHash11getNextGridERNS_12Vector3int32ERKN3G3D3RayEf(self, grid, ray, maxDist);
}
extern "C" void _ZN3RBX11SpatialHash25onPrimitiveExtentsChangedEPNS_9PrimitiveE(void*, void*);
extern "C" void _ZN3RBX11SpatialHash4stepERKN3G3D5ArrayIPNS_9PrimitiveEEE(void* self, const void* prims) {
	if (!self || !prims) return;
	const G3D::Array<RBX::Primitive*>& arr = *reinterpret_cast<const G3D::Array<RBX::Primitive*>*>(prims);
	for (int i = 0; i < arr.size(); ++i) {
		_ZN3RBX11SpatialHash25onPrimitiveExtentsChangedEPNS_9PrimitiveE(self, arr[i]);
	}
}
extern "C" void _ZN3RBX5Clump13addRigidChildEPNS_9PrimitiveEPNS_5JointES2_(void*, void*, void*);
extern "C" void _ZN3RBX5Clump16updateRigidChildEPNS_9PrimitiveEPNS_5JointES2_(void* p, void* j, void* c) {
	_ZN3RBX5Clump13addRigidChildEPNS_9PrimitiveEPNS_5JointES2_(p, j, c);
}
extern "C" const RBX::Guid* _ZNK3RBX9Primitive7getGuidEv(const void* self) {
	return reinterpret_cast<const RBX::Guid*>(reinterpret_cast<const char*>(self) + 8);
}
extern "C" int _ZN3RBX4Guid7compareEPKS0_S2_S2_S2_(const RBX::Guid* a0, const RBX::Guid* a1, const RBX::Guid* b0, const RBX::Guid* b1) {
	int c = RBX::Guid::compare(a0, b0);
	return c ? c : RBX::Guid::compare(a1, b1);
}
extern "C" bool _ZNK3RBX9Primitive7hitTestERKN3G3D3RayERNS1_7Vector3ERb(const RBX::Primitive* self, const G3D::Ray& worldRay, G3D::Vector3& worldHitPoint, bool& inside) {
	inside = false;
	const RBX::PartInstance* pi = self ? RBX::PartInstance::fromPrimitiveConst(self) : 0;
	if (!pi) return false;
	RBX::Part part = pi->getPart();
	G3D::Ray localRay = part.coordinateFrame.toObjectSpace(worldRay);
	G3D::Vector3 half = part.gridSize * 0.5f;
	inside = (std::fabs(localRay.origin.x) <= half.x && std::fabs(localRay.origin.y) <= half.y && std::fabs(localRay.origin.z) <= half.z);
	G3D::Vector3 localHit;
	bool hit = RBX::HitTest::hitTest(part, localRay, localHit, 1.0f);
	if (hit) worldHitPoint = part.coordinateFrame.pointToWorldSpace(localHit);
	return hit;
}
extern "C" void _ZN3RBX17ICharacterSubject14getIgnorePrimsERNSt3__26vectorIPKNS_9PrimitiveENS1_9allocatorIS5_EEEE(void*, void*) {}
extern "C" void _ZN3RBX17ICharacterSubject14tellCameraNearEf(void*, float) {}
// Donor names of World2008.h's preparePrimitives 005e9550 / gatherActivePrimitives 005e9bb0 (RBXWorldRecovery_005e9170.cpp).
extern "C" void _ZN3RBX5World12sub_005e9550Ei(void*, int);
extern "C" void _ZN3RBX5World12sub_005e9bb0Ev(void*);
extern "C" void _ZN3RBX5World17preparePrimitivesEj(void* w, unsigned u) { _ZN3RBX5World12sub_005e9550Ei(w, (int)u); }
extern "C" void _ZN3RBX5World22gatherActivePrimitivesEv(void* w) { _ZN3RBX5World12sub_005e9bb0Ev(w); }
extern "C" void _ZN3RBX5HUMAN13HumanoidState13render3dAdornEPNS_5AdornE(void*, void*) {}

// 2008-06 native TreeStage::getTopPrimitive (005e7490 / Inferred_005e7490.cpp): returns child primitive of active joint.
extern "C" void* _ZN3RBX9TreeStage15getTopPrimitiveEPNS_5JointE(void* j) {
	if (!j) return 0;
	char* p0 = *reinterpret_cast<char**>(reinterpret_cast<char*>(j) + 0x0c);
	char* p1 = *reinterpret_cast<char**>(reinterpret_cast<char*>(j) + 0x10);
	if (!p0) return p1;
	if (!p1) return p0;
	char* b0 = *reinterpret_cast<char**>(p0 + 0xa0);
	char* b1 = *reinterpret_cast<char**>(p1 + 0xa0);
	void* b0Parent = b0 ? *reinterpret_cast<void**>(b0 + 0x14) : 0;
	return (b0Parent != b1) ? static_cast<void*>(p1) : static_cast<void*>(p0);
}

extern "C" void* _ZN3RBX7SimBodyD1Ev(void* self) { return self; }
extern "C" void* _ZN3RBX9SleepInfoD1Ev(void* self) { return self; }

// PartInstance static reflection descriptors (2008 XML uses lowercase "size" and "shape").
char sPart[] = "Part";
extern "C" void _ZN3RBX9Primitive9setAnchorEb(void*, bool);
bool PartInstance::getAnchored() const {
	const unsigned char* p = reinterpret_cast<const unsigned char*>(&primitive);
	return (p[0xa8] | p[0xa9] | p[0xaa]) != 0;
}
void PartInstance::setAnchored(bool value) {
	if (value != getAnchored()) {
		_ZN3RBX9Primitive9setAnchorEb(&primitive, value);
		raisePropertyChanged(prop_Anchored);
	}
}
const Reflection::PropDescriptor<PartInstance, bool> PartInstance::prop_Anchored(
	"Anchored", "Behavior", &PartInstance::getAnchored, &PartInstance::setAnchored, Reflection::PropertyDescriptor::STANDARD);
const Reflection::EnumPropDescriptor<PartInstance, Part::PartType> PartInstance::prop_shapeXml(
	"shape", "Part", &PartInstance::getPartType, &PartInstance::setPartTypeXml, Reflection::PropertyDescriptor::STREAMING);
const Reflection::PropDescriptor<PartInstance, bool> PartInstance::prop_CanCollide(
	"CanCollide", "Behavior", &PartInstance::getCanCollide, &PartInstance::setCanCollide, Reflection::PropertyDescriptor::STANDARD);
const Reflection::PropDescriptor<PartInstance, G3D::Vector3> PartInstance::prop_Size(
	"size", "Part", &PartInstance::getPartSizeXml, &PartInstance::setPartSizeXml, Reflection::PropertyDescriptor::STREAMING);
Reflection::SignalDesc<PartInstance, void(boost::shared_ptr<Instance>)> PartInstance::event_Touched("Touched", "part");

namespace Stats {
Item::Item() : val(0.0) {}
Item::Item(const char* name) : val(0.0) {
	if (name) setName(name);
}
template<>
Item* Item::createBoundChildItem<unsigned long>(const char* name, const unsigned long&) {
	return createChildItem(name);
}
template<>
void Item::formatValue<unsigned long>(const unsigned long& v) {
	formatValue(static_cast<double>(v), "%lu", v);
}
} // namespace Stats

namespace Reflection {
template<>
const Type& Type::singleton<TextureId>() {
	return Type::singleton<ContentId>();
}

template<>
const Type& Type::singleton<Soundscape::SoundId>() {
	return Type::singleton<ContentId>();
}
} // namespace Reflection
} // namespace RBX

const RBX::Name& tag_X = RBX::Name::declare("X", -1);
const RBX::Name& tag_Y = RBX::Name::declare("Y", -1);
const RBX::Name& tag_Z = RBX::Name::declare("Z", -1);
const RBX::Name& tag_R = RBX::Name::declare("R", -1);
const RBX::Name& tag_G = RBX::Name::declare("G", -1);
const RBX::Name& tag_B = RBX::Name::declare("B", -1);
const RBX::Name& tag_R00 = RBX::Name::declare("R00", -1);
const RBX::Name& tag_R01 = RBX::Name::declare("R01", -1);
const RBX::Name& tag_R02 = RBX::Name::declare("R02", -1);
const RBX::Name& tag_R10 = RBX::Name::declare("R10", -1);
const RBX::Name& tag_R11 = RBX::Name::declare("R11", -1);
const RBX::Name& tag_R12 = RBX::Name::declare("R12", -1);
const RBX::Name& tag_R20 = RBX::Name::declare("R20", -1);
const RBX::Name& tag_R21 = RBX::Name::declare("R21", -1);
const RBX::Name& tag_R22 = RBX::Name::declare("R22", -1);

// G3D 6.09 GLG3Dcpp/DXCaps.cpp DXCaps::videoMemorySize (Windows-only unit; `#ifdef G3D_WIN32` compiles it out here).
// Upstream: CoCreateInstance(CLSID_DirectDraw, IID_IDirectDraw2) then GetAvailableVidMem, cached in statics. The
// browser has no DirectDraw COM server, so CoCreateInstance fails and the upstream failure path returns 0 (as
// Ogre::getVideoMemory in BrowserOgreRenderer.cpp).
namespace G3D {
class DXCaps { public: static unsigned long long videoMemorySize(); };
unsigned long long DXCaps::videoMemorySize() {
	static unsigned long totalVidSize = 0;
	static bool init = false;
	if (init) return totalVidSize;
	init = true;
	return totalVidSize;
}
}

namespace G3D {
// G3D 6.09 RegistryUtil (G3D_WIN32 only). The browser has no registry, so every key is absent: readString returns
// false and leaves valueData unchanged, as RegistryUtil::readString does for a missing key.
class RegistryUtil { public: static bool readString(const std::string& key, std::string& valueData); };
bool RegistryUtil::readString(const std::string&, std::string&) { return false; }
}

// Clothing/decal texture scale 009326f8: .data float, 1.0f at startup (CRobloxWnd::createRenderer 0045d4c0 halves it only on
// low video memory). The native OneBuildDataZero unit that defined it is excluded from the browser link, so every reader hit
// address 0 (= 0.0f) and TextureProxy::resolve scaled the 408x408 clothing atlas to 0x0 ("divide by zero" in Image::resize).
extern "C" float g_009326f8 = 1.0f;
