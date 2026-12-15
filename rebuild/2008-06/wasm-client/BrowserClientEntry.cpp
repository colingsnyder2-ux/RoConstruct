// Minimal WebAssembly host for the 2008-06 Roblox C++ client.
// No fake game/camera/raycast/Lua glue: only DataModel lifecycle,
// UserInputBase -> DataModel::processEvent forwarding, and ScriptContext execution.
#include <emscripten.h>
#include <cstdio>
#include <cstring>
#include <cctype>
#include <exception>
#include <sstream>
#include <string>
#include <vector>

#include "v8datamodel/DataModel.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/Camera.h"
#include "v8datamodel/UserController.h"
#include "script/ScriptContext.h"
#include "util/UserInputBase.h"
#include "util/UIEvent2008.h"
#include "v8tree/Service.h"
#include "v8xml/SerializerV2.h"
#include "util/standardout.h"
#include "ViewVerbs.h"
#include "v8datamodel/Selection.h"
#include "NativeCameraCommands.h"
#include "StandardVerbs.h"
#include "v8datamodel/ToolsPart.h"
#include "v8datamodel/ChangeHistoryService.h"
#include "v8datamodel/BrickColor.h"
#include "reflection/enumconverter.h"
#include "util/InsertMode.h"
#include "util/RunStateOwner.h"
#include <cstdint>
#include <memory>
#include <typeinfo>
#include <cxxabi.h>
#include "Network/Players.h"
#include "Network/Player.h"

namespace RBX { void recordCameraHistory(const char*, const Instance*); }   // 0058c5c0
std::string browserWritePlace(RBX::DataModel* dataModel);   // recovered/WorkspaceSaveBrowser.cpp
std::string browserWriteSelection(RBX::DataModel* dataModel);   // recovered/WorkspaceSaveBrowser.cpp

namespace RBXBrowserOgre {
int init();
void bindDataModel(boost::shared_ptr<RBX::DataModel> dm);
void renderFrame();
}
void browserCreateMainFrame();
void AfxBrowserPumpMessages();  // BrowserMfcCompat.cpp: CRobloxApp::InitInstance main frame

namespace {

class BrowserUserInput : public RBX::UserInputBase {
public:
	bool keys[512];
	G3D::Vector2 cursorPos;
	WrapMode wrapMode;
	// DxUserInput::getWindowCursorPosition 00467bf0 is GetCursorPos + ScreenToClient: with the pointer elsewhere on the
	// desktop it lies outside the client rect, so UserInputBase::renderGameCursor draws the cursor off-view. A page
	// cannot read the desktop pointer, so until the pointer is over the page (and after it leaves) it is off-view.
	static G3D::Vector2 offView() { return G3D::Vector2(-32768.0f, -32768.0f); }
	BrowserUserInput() : cursorPos(offView()), wrapMode((WrapMode)0) { std::memset(keys, 0, sizeof(keys)); }
	G3D::Vector2 getCursorPosition() override { return cursorPos; }
	void setWrapMode(WrapMode m) override { wrapMode = m; }
	WrapMode getWrapMode() const override { return wrapMode; }
	void centerCursor() override {}
	bool keyDown(SDLKey code) const override {
		int k = (int)code;
		return (k >= 0 && k < 512) ? keys[k] : false;
	}
	void setKeyState(SDLKey code, bool down) override {
		int k = (int)code;
		if (k >= 0 && k < 512) keys[k] = down;
	}
};

BrowserUserInput gInput;

// The browser console plays the part of Studio's Output window: a StandardOut listener.
class ConsoleOutput : public RBX::Listener<RBX::StandardOut, RBX::StandardOutMessage> {
protected:
	void onEvent(const RBX::StandardOut*, RBX::StandardOutMessage message) {
		static const char* kinds[] = { "", "INFO ", "WARNING ", "ERROR " };
		std::fprintf(message.type >= RBX::MESSAGE_WARNING ? stderr : stdout, "[Output] %s%s\n",
		             kinds[message.type & 3], message.message.c_str());
	}
};
ConsoleOutput gConsoleOutput;
boost::shared_ptr<RBX::DataModel> gDataModel;
std::string gLastError;
// CRobloxView slots 0x1e4/0x1e8/0x1ec (0045a4a0): the DataModel verbs the view creates in OnInitialUpdate.
// InsertModelFromRoblox (0x1e0) and Help (0x1dc) need the MFC view itself and have no browser counterpart.
std::unique_ptr<ToggleFullscreenVerb> gFullscreenVerb;
std::unique_ptr<ToggleIDEModeVerb> gIdeModeVerb;
std::unique_ptr<LockPlayModeVerb> gLockPlayModeVerb;

// CRobloxDoc::initializeCommands (DocumentInitialize.cpp) owns the Workspace camera verbs that the HUD camera
// buttons (GuiBuilder::buildRightPaletteItems) and the view accelerators look up by name. ReportAbuse / Exit
// need the MFC document itself and have no browser counterpart.
std::vector<std::unique_ptr<RBX::Verb>> gDocVerbs;

void createDocVerbs(RBX::Workspace* ws) {
	gDocVerbs.emplace_back(new RBX::FixedCameraCommand(ws));
	gDocVerbs.emplace_back(new RBX::CameraPanLeftCommand(ws));
	gDocVerbs.emplace_back(new RBX::CameraPanRightCommand(ws));
	gDocVerbs.emplace_back(new RBX::CameraTiltUpCommand(ws));
	gDocVerbs.emplace_back(new RBX::CameraTiltDownCommand(ws));
	gDocVerbs.emplace_back(new RBX::CameraZoomInCommand(ws));
	gDocVerbs.emplace_back(new RBX::CameraZoomOutCommand(ws));
	gDocVerbs.emplace_back(new RBX::CameraCenterCommand(ws));
	gDocVerbs.emplace_back(new RBX::CameraZoomExtentsCommand(ws));
	gDocVerbs.emplace_back(new RBX::CameraModelViewCommand(ws));
}

// CRobloxDoc::initializeCommands creates the document's StandardVerbs (ctor 00450450) on the DataModel first:
// Delete, SelectAll, Group, Duplicate, Run / Stop / Reset and the TToolVerb tools ("ArrowTool", "ResizeTool",
// "AxisMoveTool", "FillTool", "GameTool", "CloneTool", "HammerTool", ...) that the Studio toolbar binds and
// HopperBin::onSelectCommand 005d0ec0 looks up by name (BinType + "Tool").
std::unique_ptr<RBX::StandardVerbs> gStandardVerbs;
// Studio edit mode (no Play Solo): the place loads with RunService stopped and no local player, so
// Workspace::setMouseCommand 005a1fc0 falls back to the ArrowTool. Play Solo is a separate load of the saved place.
bool gPlaySolo = true;
bool gHeadless = false;   // Node game server (mp_server.cjs): DataModel only, no Ogre/GL

void releaseViewVerbs() {
	gDocVerbs.clear();
	gStandardVerbs.reset();
	gLockPlayModeVerb.reset();
	gIdeModeVerb.reset();
	gFullscreenVerb.reset();
}

void createViewVerbs(RBX::DataModel* dm) {
	gFullscreenVerb.reset(new ToggleFullscreenVerb(dm));
	gIdeModeVerb.reset(new ToggleIDEModeVerb(dm));
	gLockPlayModeVerb.reset(new LockPlayModeVerb(dm));
}

// Avatar chosen on the page (name + BrickColor numbers per limb, 2008 BodyColors properties); applied through the real
// Player.Name / BodyColors instance when the character spawns and again on demand.
std::string gAvatarName = "Player";
int gAvatarColors[6] = { 226, 226, 226, 28, 23, 23 };   // BodyColors ctor defaults (head, L arm, R arm, torso, L leg, R leg)
// Player.CharacterAppearance: ";"-separated rbxasset:// urls of Hat/Shirt/Pants .rbxm files (stage_avatar_assets.py). The 2008
// engine loads them in Player::loadCharacterAppearance 00495380 (ContentProvider::load + setAppearanceParent) on every spawn.
std::string gAvatarAppearance;

std::string avatarApplyScript() {
	char buf[1024];
	// Defined as _G.rcApplyAvatar so the respawn loop in playSoloScript re-applies the page avatar to each new character.
	std::snprintf(buf, sizeof(buf),
		"_G.rcApplyAvatar = function()\n"
		"local p = game:GetService('Players').LocalPlayer\n"
		"if p then\n"
		"p.Name = '%s'\n"
		"local c = p.Character\n"
		"if c then\n"
		"local o = c:FindFirstChild('Body Colors')\n"
		"if not o then o = Instance.new('BodyColors') o.Parent = c end\n"
		"o.HeadColor = BrickColor.new(%d) o.LeftArmColor = BrickColor.new(%d) o.RightArmColor = BrickColor.new(%d)\n"
		"o.TorsoColor = BrickColor.new(%d) o.LeftLegColor = BrickColor.new(%d) o.RightLegColor = BrickColor.new(%d)\n"
		"end\n"
		"end\n"
		"end\n"
		"_G.rcApplyAvatar()\n",
		gAvatarName.c_str(), gAvatarColors[0], gAvatarColors[1], gAvatarColors[2], gAvatarColors[3], gAvatarColors[4], gAvatarColors[5]);
	return buf;
}

// LoadCharacter parses every CharacterAppearance item (ContentProvider + XML); one unreadable item ("tag expected") throws and
// would end the calling script before RunService:Run(): retry with the default character, so the game always starts.
std::string safeLoadCharacter() {
	return "if not pcall(function() p:LoadCharacter() end) then print('Avatar items failed to load; using the default character') "
	       "p.CharacterAppearance = '' p:LoadCharacter() end\n";
}

std::string appearanceScript() {
	if (gAvatarAppearance.empty()) return "";
	return "pcall(function() game:GetService('Players').LocalPlayer.CharacterAppearance = '" + gAvatarAppearance + "' end)\n";
}

// Respawn, as the 2008 join scripts did it (the engine itself has none). The "Bricks: N Connectors: N" overlay
// (game:SetMessageBrickCount(), DataModel::renderPass2d 0057a1b0) belongs to the multiplayer join only (Novetus
// script2008M.lua CSConnect), so solo play does not show it.
// - Novetus script2008M.lua CSServer PlayerAdded loop (same family as 2007M CSMPFunctions): when Humanoid.Health == 0
//   (or the Character left the tree) wait 5 s, Player:LoadCharacter(), unless Lighting has a DisableRespawns child.
//   Adapted: the local player, 0.25 s poll instead of wait(0.001);
//   delay(0, f) because the 2008 Lua environment has no spawn().
// spawn(f): the 2008-06 openState 005aefa0 registers only wait and delay, but 2007-era place scripts (e.g. Thrillville)
// call the global spawn and die on their first line without it. Defined as delay(0, f) right after the DataModel is
// created, because place scripts start while the place is still loading.
static const char* kSpawnPrelude = "if _G.spawn == nil then _G.spawn = function(f) delay(0, f) end end\n";   // script envs inherit _G through __index

std::string playSoloScript() {
	return "local p = game:GetService('Players'):CreateLocalPlayer(0)\n" + appearanceScript() + safeLoadCharacter() +
	       // HealthHud::render2d 00656690 draws only when ServiceProvider::find<Visit> succeeds; the 2008 join scripts
	       // (Novetus script2008M.lua CSServer/CSConnect/CSSolo) create the service with this call.
	       "pcall(function() game:GetService('Visit'):SetUploadUrl('') end)\n" + avatarApplyScript() +
	       "game:GetService('RunService'):Run()\n"
	       "delay(0, function()\n"
	       "while true do\n"
	       "wait(0.25)\n"
	       "if game.Lighting:FindFirstChild('DisableRespawns') == nil then\n"
	       "local c = p.Character\n"
	       "local h = c and c:FindFirstChild('Humanoid')\n"
	       "if c and ((h and h.Health == 0) or c.Parent == nil) then\n"
	       "wait(5)\n"
	       "p:LoadCharacter()\n"
	       "_G.rcApplyAvatar()\n"
	       "end\n"
	       "end\n"
	       "end\n"
	       "end)\n";
}

} // namespace

extern "C" {

EMSCRIPTEN_KEEPALIVE
const char* rbx_get_last_error() {
	return gLastError.c_str();
}

// CRobloxApp::Run (native-classes/CRobloxApp.cpp): `Impersonator impersonator(LocalGUI); return CWinApp::Run();` - every message the 2008 app
// handled (document open, menu verbs, rendering) ran as LocalGUI, which holds Administrator (Context::isInRole
// 005cf070). The browser has no message loop to wrap, so the page holds the same impersonation for its lifetime.
// Without it page-driven work (place loads, verbs, rendering) ran as Anonymous instead of LocalGUI.
static void enterAppSecurityContext() {
	static RBX::Security::Impersonator* app = new RBX::Security::Impersonator(RBX::Security::LocalGUI);
	(void)app;
}

// CRobloxApp::InitInstance's `static NativeClassRegistration classes` (005c3ca0): builds every class descriptor up front.
// Descriptors otherwise register lazily on first use here (no static initializers), and a multiplayer peer's
// DescriptorDictionary entry only resolves for classes this process already has (Rotate, Hopper, ...).
class NativeClassRegistration { public: NativeClassRegistration(); };
static void registerAllClasses() { static NativeClassRegistration classes; (void)classes; }

EMSCRIPTEN_KEEPALIVE
int rbx_init() {
	gLastError.clear();
	enterAppSecurityContext();
	try {
		if (!RBXBrowserOgre::init()) {
			gLastError = "Ogre::VisualEngine init failed";
			return 0;
		}
		browserCreateMainFrame();
		RBX::StandardOut::singleton()->addListener(&gConsoleOutput);
		registerAllClasses();
		gDataModel = RBX::DataModel::createDataModel(false);
		return gDataModel ? 1 : 0;
	} catch (const std::exception& e) {
		gLastError = e.what();
		return 0;
	}
}

// Headless game server (Node): the same 2008 DataModel without the Ogre VisualEngine or the MFC frame.
EMSCRIPTEN_KEEPALIVE
int rbx_init_headless() {
	gLastError.clear();
	enterAppSecurityContext();
	gHeadless = true;
	gPlaySolo = false;
	try {
		RBX::StandardOut::singleton()->addListener(&gConsoleOutput);
		registerAllClasses();
		gDataModel = RBX::DataModel::createDataModel(false);
		return gDataModel ? 1 : 0;
	} catch (const std::exception& e) {
		gLastError = e.what();
		return 0;
	}
}

EMSCRIPTEN_KEEPALIVE
int rbx_exec_script(const char* code) {
	if (!gDataModel || !code) return 0;
	try {
		RBX::ScriptContext* sc = RBX::ServiceProvider::create<RBX::ScriptContext>(gDataModel.get());
		if (!sc) return 0;
		sc->executeInNewThread(RBX::Security::TrustedCOM, code, "PlaySolo");
		return 1;
	} catch (const std::exception& e) {
		gLastError = e.what();
		std::fprintf(stderr, "[ScriptContext] %s\n", e.what());
		return 0;
	}
}

// Page avatar panel hats/shirt/pants: urls (see gAvatarAppearance, sanitised to url characters). apply=1 sets the live
// player's CharacterAppearance and respawns, as a 2008 server did after an avatar change (hats are Accoutrements that the
// appearance reload does not remove).
EMSCRIPTEN_KEEPALIVE
void rbx_set_avatar_appearance(const char* urls, int apply) {
	std::string a;
	for (const char* c = urls ? urls : ""; *c; ++c)
		if (std::isalnum((unsigned char)*c) || std::strchr("_.:/;-", *c)) a += *c;
	gAvatarAppearance = a;
	if (apply)
		rbx_exec_script(("local p = game:GetService('Players').LocalPlayer\nif p then\n" + appearanceScript() + safeLoadCharacter() + "_G.rcApplyAvatar()\nend\n").c_str());
}

// Page avatar panel: name (sanitised, <= 20 chars) and six BrickColor numbers; apply=1 re-applies to the live character.
EMSCRIPTEN_KEEPALIVE
void rbx_set_avatar(const char* name, int head, int leftArm, int rightArm, int torso, int leftLeg, int rightLeg, int apply) {
	std::string n;
	for (const char* c = name ? name : ""; *c && n.size() < 20; ++c)
		if (std::isalnum((unsigned char)*c) || *c == ' ' || *c == '_') n += *c;
	if (!n.empty()) gAvatarName = n;
	int v[6] = { head, leftArm, rightArm, torso, leftLeg, rightLeg };
	for (int i = 0; i < 6; ++i) gAvatarColors[i] = v[i];
	if (apply) rbx_exec_script(avatarApplyScript().c_str());
}

// Load-time place patches (revival-style compatibility edits; the engine code itself is untouched):
// - <![CDATA[...]]> (later Studios): the 2008 TextXmlParser has no CDATA support (no "CDATA" string in the exe), so the
//   section becomes the entity-escaped text the 2008 writer (encodedWrite 0058e4a0) emits; decodeString restores it.
// - Saved Player items (a Studio session saved with its local player, e.g. grow-a-brick): Player::Player requires
//   permission 3 (NetworkPlayer.cpp, Context::isInRole 005cf070: Replicator/trusted only), so a 2008 document load threw
//   "cannot create a Player". A Player is session state, never place content: drop the item (its subtree included).
// - A Humanoid that is a direct child of the Workspace ("Destroy the Simpsons": Health 0): Workspace is a ModelInstance, so
//   HUMAN::Dead (00666d30) takes it for the character and breakJoints()es the whole place on the first step (models fall
//   apart, the spawned character dies). It drives no character: drop it too.
static std::string patchPlaceXml(const std::string& in) {
	std::string out;
	out.reserve(in.size());
	size_t i = 0;
	std::vector<bool> items;   // open <Item>s: is it the Workspace
	while (i < in.size()) {
		size_t lt = in.find('<', i);
		if (lt == std::string::npos) { out.append(in, i, std::string::npos); break; }
		out.append(in, i, lt - i);
		if (in.compare(lt, 9, "<![CDATA[") == 0) {
			size_t end = in.find("]]>", lt + 9);
			if (end == std::string::npos) end = in.size();
			for (size_t k = lt + 9; k < end; ++k) {
				char c = in[k];
				if (c == '&') out += "&amp;"; else if (c == '<') out += "&lt;"; else if (c == '>') out += "&gt;"; else out += c;
			}
			i = end + 3 < in.size() ? end + 3 : in.size();
		} else if (in.compare(lt, 20, "<Item class=\"Player\"") == 0 ||
		           (items.size() == 1 && items[0] && in.compare(lt, 22, "<Item class=\"Humanoid\"") == 0)) {
			int depth = 0;
			size_t k = lt;
			while (k < in.size()) {
				size_t open = in.find("<Item ", k), close = in.find("</Item>", k);
				if (close == std::string::npos) { k = in.size(); break; }
				if (open != std::string::npos && open < close) { ++depth; k = open + 6; }
				else { k = close + 7; if (--depth == 0) break; }
			}
			i = k;
		} else {
			if (in.compare(lt, 6, "<Item ") == 0) items.push_back(in.compare(lt, 23, "<Item class=\"Workspace\"") == 0);
			else if (!items.empty() && in.compare(lt, 7, "</Item>") == 0) items.pop_back();
			out += '<';
			i = lt + 1;
		}
	}
	return out;
}

EMSCRIPTEN_KEEPALIVE
int rbx_load_rbxl(const char* xml, int len) {
	gLastError.clear();
	if (!xml || len <= 0) {
		gLastError = "Empty XML input";
		return 0;
	}
	try {
		// The renderer keeps drawing the bound DataModel's HUD, whose widgets hold raw Verb* of the verbs released below. A load that
		// throws (bad XML, unsupported place) returns before the final bindDataModel, so unbind the old document first or the next
		// frame calls through the destroyed verbs (VerbWidget::isEnabled trap). The 2008 app closed the old view with its document.
		if (!gHeadless) RBXBrowserOgre::bindDataModel(boost::shared_ptr<RBX::DataModel>());
		releaseViewVerbs();
		gDataModel.reset();
		gDataModel = RBX::DataModel::createDataModel(false);
		if (!gDataModel) return 0;
		rbx_exec_script(kSpawnPrelude);
		std::istringstream stream(patchPlaceXml(std::string(xml, static_cast<size_t>(len))));
		SerializerV2 serializer;
		serializer.load(stream, gDataModel.get());
		if (RBX::Workspace* ws = gDataModel->getWorkspace()) {
			ws->joinAllHack();
		}
		if (RBX::ControllerService* cs = RBX::ServiceProvider::create<RBX::ControllerService>(gDataModel.get())) {
			cs->setHardwareDevice(&gInput);
		}
		gStandardVerbs.reset(new RBX::StandardVerbs(gDataModel.get()));
		if (RBX::Workspace* ws = gDataModel->getWorkspace()) createDocVerbs(ws);
		createViewVerbs(gDataModel.get());
		if (!gHeadless) RBXBrowserOgre::bindDataModel(gDataModel);
		if (gPlaySolo) {
			rbx_exec_script(playSoloScript().c_str());
		} else if (RBX::Workspace* ws = gHeadless ? NULL : gDataModel->getWorkspace()) {
			// CRobloxDoc::OnOpenDocument (CRobloxDoc.cpp 0045xxxx) enables the ChangeHistoryService once the document is loaded.
			{ RBX::DataModel::Lock lock(gDataModel); gDataModel->create<RBX::ChangeHistoryService>()->setEnabled(true); }
			ws->setDefaultMouseCommand();   // Studio edit mode, no local player: the ArrowTool
		}
		return 1;
	} catch (const std::exception& e) {
		gLastError = e.what();
		return 0;
	}
}

extern "C" void rbx_mp_pump();   // BrowserNetworkCompat.cpp

// Sim steps since the previous rendered frame: ForceField's per-render sparkle advances by this (probe_datamodel.py patch).
static unsigned gSimSteps = 0, gSimStepsAtRender = 0;
extern "C" int rbxBrowserFrameSteps = 1;

EMSCRIPTEN_KEEPALIVE
int rbx_step(float dt) {
	if (!gDataModel) return 0;
	try {
		AfxBrowserPumpMessages();   // the thread message loop that delivers CWnd::PostMessage (view/frame verbs)
		rbx_mp_pump();              // RakPeer::RunUpdateCycle of each started peer (the 2008 network thread's loop body)
		gDataModel->step(dt);
		++gSimSteps;
		return 1;
	} catch (const std::exception& e) {
		gLastError = e.what();
		return 0;
	}
}

EMSCRIPTEN_KEEPALIVE
void rbx_render() {
	rbxBrowserFrameSteps = (int)(gSimSteps - gSimStepsAtRender);
	gSimStepsAtRender = gSimSteps;
	try {
		RBXBrowserOgre::renderFrame();
	} catch (const std::exception& e) {
		std::fprintf(stderr, "[render] std::exception %s\n", e.what());
		throw;
	} catch (...) {
		const std::type_info* t = abi::__cxa_current_exception_type();
		std::fprintf(stderr, "[render] exception type %s\n", t ? t->name() : "?");
		throw;
	}
}

EMSCRIPTEN_KEEPALIVE
void rbx_input_key(int sdlKey, int sdlMod, int down) {
	if (sdlKey >= 0 && sdlKey < 512) gInput.keys[sdlKey] = (down != 0);
	if (!gDataModel) return;
	RBX::UIEvent ev(&gInput, down ? RBX::UIEvent::KEY_DOWN : RBX::UIEvent::KEY_UP,
	                static_cast<SDLKey>(sdlKey), static_cast<SDLMod>(sdlMod));
	gDataModel->processEvent(ev);
}

EMSCRIPTEN_KEEPALIVE
void rbx_input_pointer_left() {
	gInput.cursorPos = BrowserUserInput::offView();
}

EMSCRIPTEN_KEEPALIVE
void rbx_input_mouse(int eventType, int x, int y, int dx, int dy, int w, int h) {
	gInput.cursorPos = G3D::Vector2(static_cast<float>(x), static_cast<float>(y));
	if (!gDataModel) return;
	// DxUserInput::processMouse 004685b0: a non-zero wrapped delta (WRAP_CENTER, 00469320: raw delta added) goes to
	// Workspace::onWrapMouse 005a0220 (Camera::onWrapMouse tilt/pan) before MOUSE_DELTA, then MOUSE_MOVE is posted.
	if (eventType == RBX::UIEvent::MOUSE_DELTA && gInput.wrapMode == RBX::UserInputBase::WRAP_CENTER && (dx || dy)) {
		if (RBX::Workspace* ws = gDataModel->getWorkspace())
			ws->onWrapMouse(G3D::Vector2(static_cast<float>(dx), static_cast<float>(dy)));
	}
	RBX::UIEvent ev(&gInput, static_cast<RBX::UIEvent::EventType>(eventType),
	                G3D::Vector2int16(static_cast<G3D::int16>(x), static_cast<G3D::int16>(y)),
	                G3D::Vector2int16(static_cast<G3D::int16>(dx), static_cast<G3D::int16>(dy)),
	                G3D::Vector2int16(static_cast<G3D::int16>(w), static_cast<G3D::int16>(h)));
	gDataModel->processEvent(ev);
}

// Page chat bar (the browser counterpart of CChatPrompt, whose OnChar sends the text through Players::chat 0049cb30).
// Players::chat always sends through its RakPeer first (peer is NULL without a game server), so the offline path does the
// part of chat() that follows the Send: Notifier<Players, ChatMessage>::raise, which the HUD's ChatOutput::onEvent
// 00650cc0 listens to. The raise member is protected, hence the derived accessor (never instantiated).
namespace {
struct PlayersChatRaise : RBX::Network::Players {
	static void raise(RBX::Network::Players* p, const RBX::Network::ChatMessage& m) {
		static_cast<PlayersChatRaise*>(p)->RBX::Notifier<RBX::Network::Players, RBX::Network::ChatMessage>::raise(m);
	}
};
}

extern "C" EMSCRIPTEN_KEEPALIVE
int rbx_chat_local(const char* text) {
	if (!gDataModel || !text || !*text) return 0;
	try {
		RBX::Network::Players* players = RBX::ServiceProvider::create<RBX::Network::Players>(gDataModel.get());
		RBX::Network::Player* local = players ? players->getLocalPlayer() : NULL;
		if (!local) return 0;
		RBX::Network::ChatMessage event(text, boost::static_pointer_cast<RBX::Network::Player>(local->shared_from_this()));
		PlayersChatRaise::raise(players, event);
		return 1;
	} catch (const std::exception& e) {
		gLastError = e.what();
		return 0;
	}
}

// ---- Studio edit mode (page Edit tab) ----

// Next rbx_load_rbxl: 1 = Play Solo (player + RunService:Run), 0 = Studio edit mode.
EMSCRIPTEN_KEEPALIVE
void rbx_set_play_solo(int playSolo) {
	gPlaySolo = playSolo != 0;
}

// Read back for the experimental Jolt tick (world2008_snapshot.cpp): in
// multiplayer the server owns character physics, so shadow write-back must
// not overwrite receiver-driven Humanoid assemblies.
extern "C" int rbx_play_solo() { return gPlaySolo ? 1 : 0; }

// A verb by name, as the Studio toolbar and HopperBin::onSelectCommand 005d0ec0 drive it: DataModel VerbContainer
// getVerb 00583380, then the Workspace's (camera verbs). doIt=1 runs Verb::doIt(&workspace->getDataState()) when
// isEnabled. Returns 0 if no such verb, else 1 | 2 (enabled) | 4 (checked), read after doIt.
EMSCRIPTEN_KEEPALIVE
int rbx_verb(const char* name, int doIt) {
	if (!gDataModel || !name) return 0;
	gLastError.clear();
	RBX::Workspace* ws = gDataModel->getWorkspace();
	RBX::Verb* verb = gDataModel->getVerb(std::string(name));
	if (!verb && ws) verb = ws->getVerb(std::string(name));
	if (!verb) return 0;
	try {
		if (doIt && ws && verb->isEnabled()) verb->doIt(&ws->getDataState());
		return 1 | (verb->isEnabled() ? 2 : 0) | (verb->isChecked() ? 4 : 0);
	} catch (const std::exception& e) {
		gLastError = e.what();
		std::fprintf(stderr, "[Verb %s] %s\n", name, e.what());
		return 0;
	}
}

// Insert > Object (InsertObject verb "Insert Object", InsertObjectAction.cpp doIt): target() is the single selected
// instance, else the Workspace; the class the CInsertObjectDialog list would return is created through the same
// factory; then setParent, Selection::setSelection 00567770 and recordCameraHistory(verb name). The MFC dialog is
// the page's class list. Returns 1 on success.
EMSCRIPTEN_KEEPALIVE
int rbx_insert_object(const char* className) {
	if (!gDataModel || !className) return 0;
	gLastError.clear();
	try {
		RBX::Selection* selection = RBX::ServiceProvider::create<RBX::Selection>(static_cast<const RBX::ServiceProvider*>(gDataModel.get()));
		RBX::Instance* target = selection->size() == 1 ? selection->front().get()
		                      : selection->size() == 0 ? static_cast<RBX::Instance*>(gDataModel->getWorkspace()) : NULL;
		if (!target) throw std::runtime_error("InsertObject: Target Instance is NULL");
		boost::shared_ptr<RBX::Instance> instance = RBX::AbstractFactoryProduct<RBX::Instance>::create(RBX::Name::lookup(std::string(className)));
		if (!instance) throw std::runtime_error(std::string("Unable to create an instance of type ") + className);
		if (!target->canAddChild(instance.get()))
			throw std::runtime_error(instance->getClassNameStr() + " cannot be a child of " + target->getName());
		instance->setParent(target);
		selection->setSelection(instance.get());
		RBX::recordCameraHistory("Insert Object", gDataModel.get());
		return 1;
	} catch (const std::exception& e) {
		gLastError = e.what();
		return 0;
	}
}

// Insert > Model... : CWorkspace::insert(stream, false) 0046b9d0 - SerializerV2::loadInstances, then
// RootInstance::insertInstances 005911d0 (INSERT_TO_3D_VIEW, ALLOW_PROMPTS) and select the result when RS_NORMAL.
static RBX::Instance* findInstance(RBX::Instance* root, uintptr_t id);
static int insertModelInto(const char* xml, int len, uintptr_t parentId);

EMSCRIPTEN_KEEPALIVE
int rbx_insert_model(const char* xml, int len) { return insertModelInto(xml, len, 0); }

// Explorer right-click > Paste Into (RT_MENU 103, id 33015): the copied model goes under the clicked instance
// (RootInstance::insertInstances with that requested parent, INSERT_TO_TREE) instead of the 3D view.
EMSCRIPTEN_KEEPALIVE
int rbx_insert_model_into(const char* xml, int len, uintptr_t parentId) { return insertModelInto(xml, len, parentId); }

static int insertModelInto(const char* xml, int len, uintptr_t parentId) {
	if (!gDataModel || !xml || len <= 0) return 0;
	gLastError.clear();
	RBX::Workspace* ws = gDataModel->getWorkspace();
	RBX::Instance* parent = parentId ? findInstance(gDataModel.get(), parentId) : NULL;
	std::vector<boost::shared_ptr<RBX::Instance> > instances;
	try {
		std::istringstream stream(patchPlaceXml(std::string(xml, static_cast<size_t>(len))));
		{
			TextXmlParser parser(stream.rdbuf());
			std::auto_ptr<XmlElement> root(parser.parse());
			SerializerV2 serializer;
			serializer.loadInstances(root.get(), instances);
		}
		ws->insertInstances(instances, parent ? parent : ws, parent ? RBX::INSERT_TO_TREE : RBX::INSERT_TO_3D_VIEW, RBX::ALLOW_PROMPTS);
		RBX::Selection* selection = RBX::ServiceProvider::create<RBX::Selection>(ws);
		if (RBX::ServiceProvider::create<RBX::RunService>(gDataModel.get())->getRunState() == RBX::RS_NORMAL)
			selection->setSelection(instances.begin(), instances.end());
		return 1;
	} catch (const std::exception& e) {
		for (size_t i = 0; i < instances.size(); ++i) instances[i]->setParent(NULL);
		gLastError = e.what();
		return 0;
	}
}

// Studio paint bucket colour (CMainFrame colour picker 00431160 sets FillTool::color).
EMSCRIPTEN_KEEPALIVE
void rbx_set_fill_color(int brickColor) {
	RBX::FillTool::color.set(RBX::BrickColor(brickColor));
}

// Explorer (CInstanceExplorer / CSelectionTreeCtrl counterpart): children of an instance as JSON
// [{"id","name","cls","n","sel"}], id 0 = the DataModel. Ids are instance addresses, checked against the live tree.
static RBX::Instance* findInstance(RBX::Instance* root, uintptr_t id) {
	if (reinterpret_cast<uintptr_t>(root) == id) return root;
	for (size_t i = 0; i < root->numChildren(); ++i)
		if (RBX::Instance* hit = findInstance(root->getChild(i), id)) return hit;
	return NULL;
}

static void jsonString(std::string& out, const std::string& s) {
	out += '"';
	for (char c : s) {
		if (c == '"' || c == '\\') { out += '\\'; out += c; }
		else if ((unsigned char)c < 0x20) { char b[8]; std::snprintf(b, sizeof(b), "\\u%04x", c); out += b; }
		else out += c;
	}
	out += '"';
}

EMSCRIPTEN_KEEPALIVE
const char* rbx_tree_children(uintptr_t id) {
	static std::string out;
	out = "[";
	if (gDataModel) {
		RBX::Instance* node = id ? findInstance(gDataModel.get(), id) : gDataModel.get();
		RBX::Selection* selection = RBX::ServiceProvider::create<RBX::Selection>(static_cast<const RBX::ServiceProvider*>(gDataModel.get()));
		for (size_t i = 0; node && i < node->numChildren(); ++i) {
			RBX::Instance* child = node->getChild(i);
			char head[64];
			std::snprintf(head, sizeof(head), "%s{\"id\":%lu,\"name\":", i ? "," : "", (unsigned long)reinterpret_cast<uintptr_t>(child));
			out += head;
			jsonString(out, child->getName());
			out += ",\"cls\":";
			jsonString(out, child->getClassNameStr());
			std::snprintf(head, sizeof(head), ",\"n\":%u,\"sel\":%d", (unsigned)child->numChildren(), selection->isSelected(child) ? 1 : 0);
			out += head;
			// Class chain (derived -> base): Metadata::Classes::lookup(descriptor, recursive) 0040xxxx falls back to the base
			// class's ReflectionMetadata entry; the page applies ExplorerOrder / ExplorerImageIndex from that entry.
			out += ",\"chain\":[";
			for (const RBX::Reflection::ClassDescriptor* cd = &child->getDescriptor(); cd; cd = cd->getBase()) {
				if (cd != &child->getDescriptor()) out += ',';
				jsonString(out, cd->name.c_str());
			}
			out += "]}";
		}
	}
	out += "]";
	return out.c_str();
}

// Insert > Object list (CInsertObjectDialog::addClasses 004202b0): every class the factory can create, kept when
// instance->canSetParent(parent) (parent = id), or, for id 0 (Insert > Service, dialog 214), when it is a Service. The
// ReflectionMetadata filter (Browsable / Deprecated / Preliminary) and the icons are applied by the page. JSON ["Class", ...].
static void insertableClasses(const RBX::Reflection::ClassDescriptor* descriptor, RBX::Instance* parent, std::string& out) {
	if (descriptor->name != RBX::Name::declare<RBX::sDataModel>()) {
		boost::shared_ptr<RBX::Instance> instance;
		try { instance = RBX::AbstractFactoryProduct<RBX::Instance>::create(descriptor->name); } catch (std::exception&) {}
		if (instance && (parent ? instance->canSetParent(parent) : dynamic_cast<RBX::Service*>(instance.get()) != NULL)) {
			if (out.size() > 1) out += ',';
			jsonString(out, descriptor->name.c_str());
		}
	}
	for (std::vector<RBX::Reflection::ClassDescriptor*>::const_iterator it = descriptor->derivedClasses_begin(); it != descriptor->derivedClasses_end(); ++it)
		insertableClasses(*it, parent, out);
}

EMSCRIPTEN_KEEPALIVE
const char* rbx_insertable(uintptr_t id) {
	static std::string out;
	out = "[";
	RBX::Instance* parent = gDataModel && id ? findInstance(gDataModel.get(), id) : NULL;
	if (gDataModel && (parent || !id)) insertableClasses(&RBX::Reflection::ClassDescriptor::rootDescriptor(), parent, out);
	out += "]";
	return out.c_str();
}

// Click in the Explorer: Selection::setSelection 00567770 (add=0) or addToSelection (add=1, ctrl-click).
EMSCRIPTEN_KEEPALIVE
int rbx_select(uintptr_t id, int add) {
	if (!gDataModel) return 0;
	RBX::Selection* selection = RBX::ServiceProvider::create<RBX::Selection>(static_cast<const RBX::ServiceProvider*>(gDataModel.get()));
	RBX::Instance* instance = id ? findInstance(gDataModel.get(), id) : NULL;
	if (!instance) { if (!add) selection->clearSelection(); return 0; }
	if (add) selection->addToSelection(instance); else selection->setSelection(instance);
	return 1;
}

// Selected instance ids as JSON (Explorer highlight).
EMSCRIPTEN_KEEPALIVE
const char* rbx_selection() {
	static std::string out;
	out = "[";
	if (gDataModel) {
		RBX::Selection* selection = RBX::ServiceProvider::create<RBX::Selection>(static_cast<const RBX::ServiceProvider*>(gDataModel.get()));
		for (std::vector<boost::shared_ptr<RBX::Instance> >::const_iterator it = selection->begin(); it != selection->end(); ++it) {
			char b[24];
			std::snprintf(b, sizeof(b), "%s%lu", out.size() > 1 ? "," : "", (unsigned long)reinterpret_cast<uintptr_t>(it->get()));
			out += b;
		}
	}
	out += "]";
	return out.c_str();
}

// Properties window (CPropGrid counterpart): the instance's reflected properties as JSON
// [{"n","c","t","v","ro"}] (name, category, type name, getStringValue, read-only), and the matching setter
// (Reflection::Property::setStringValue, as the grid's edit commit does). Returns 1 on success.
EMSCRIPTEN_KEEPALIVE
const char* rbx_props(uintptr_t id) {
	static std::string out;
	out = "[";
	RBX::Instance* node = (gDataModel && id) ? findInstance(gDataModel.get(), id) : NULL;
	try {
		bool first = true;
		if (node) {
			// The linked build has no Iterator::operator++ body, so walk the descriptor vector the iterator wraps.
			const RBX::Reflection::ClassDescriptor& cd = node->getDescriptor();
			typedef RBX::Reflection::MemberDescriptorContainer<RBX::Reflection::PropertyDescriptor> PropContainer;
			for (PropContainer::CollectionType::const_iterator it = cd.PropContainer::descriptors_begin(); it != cd.PropContainer::descriptors_end(); ++it) {
				RBX::Reflection::Property property(**it, node);
				const RBX::Reflection::PropertyDescriptor& d = property.getDescriptor();
				if (!d.isPublic() || d.isWriteOnly() || !d.hasStringValue()) continue;
				out += first ? "{\"n\":" : ",{\"n\":"; first = false;
				jsonString(out, d.name.c_str());
				out += ",\"c\":"; jsonString(out, d.category.c_str());
				out += ",\"t\":"; jsonString(out, d.type.name.c_str());
				// BrickColor: the grid item (CPropertyGridItemBrickColor 0043xxxx) shows BrickColor::name(), not the string converter.
				if (const RBX::Reflection::TypedPropertyDescriptor<RBX::BrickColor>* bc =
						dynamic_cast<const RBX::Reflection::TypedPropertyDescriptor<RBX::BrickColor>*>(&d)) {
					RBX::BrickColor color = bc->getValue(node);
					out += ",\"v\":"; jsonString(out, color.name());
					char nb[24]; std::snprintf(nb, sizeof(nb), ",\"bc\":%d", color.asInt()); out += nb;
				} else {
					out += ",\"v\":"; jsonString(out, property.getStringValue());
				}
				out += ",\"o\":"; jsonString(out, d.owner.name.c_str());
				if (const RBX::Reflection::EnumDescriptor* ed = dynamic_cast<const RBX::Reflection::EnumDescriptor*>(&d.type)) {
					out += ",\"e\":[";
					for (std::vector<const RBX::Reflection::EnumDescriptor::Item*>::const_iterator ei = ed->begin(); ei != ed->end(); ++ei) {
						if (ei != ed->begin()) out += ',';
						jsonString(out, (*ei)->name.c_str());
					}
					out += ']';
				}
				out += d.isReadOnly() ? ",\"ro\":1}" : ",\"ro\":0}";
			}
		}
	} catch (const std::exception& e) {
		std::fprintf(stderr, "[rbx_props] %s\n", e.what());
	}
	out += "]";
	return out.c_str();
}

EMSCRIPTEN_KEEPALIVE
int rbx_set_prop(uintptr_t id, const char* name, const char* value) {
	RBX::Instance* node = (gDataModel && id && name && value) ? findInstance(gDataModel.get(), id) : NULL;
	if (!node) return 0;
	gLastError.clear();
	try {
		RBX::Reflection::PropertyIterator it = node->findProperty(RBX::Name::lookup(std::string(name)));
		if (it == node->properties_end()) return 0;
		RBX::Reflection::Property property = *it;
		if (const RBX::Reflection::TypedPropertyDescriptor<RBX::BrickColor>* bc =
				dynamic_cast<const RBX::Reflection::TypedPropertyDescriptor<RBX::BrickColor>*>(&property.getDescriptor())) {
			// CPropertyGridItemBrickColor::brickColorRef -> BrickColor::parse(name)
			bc->setValue(node, RBX::BrickColor::parse(value));
			RBX::recordCameraHistory(name, gDataModel.get());   // PropGrid.cpp OnAfterEdit: waypoint named after the property
			return 1;
		}
		bool ok = property.getDescriptor().setStringValue(node, std::string(value));
		if (ok) RBX::recordCameraHistory(name, gDataModel.get());   // PropGrid.cpp OnAfterEdit: waypoint named after the property
		return ok ? 1 : 0;   // virtual slot; Property::setStringValue has no linked body
	} catch (const std::exception& e) {
		gLastError = e.what();
		return 0;
	}
}

// Edit > Copy / Cut: the selection as model XML ("" when nothing is selected); Paste goes through rbx_insert_model.
EMSCRIPTEN_KEEPALIVE
const char* rbx_copy_selection() {
	static std::string out;
	gLastError.clear();
	out.clear();
	if (!gDataModel) return out.c_str();
	try {
		out = browserWriteSelection(gDataModel.get());
	} catch (const std::exception& e) {
		gLastError = e.what();
		out.clear();
	}
	return out.c_str();
}

// Script editor (CScriptDoc / Scintilla view): one property's string value by name, public or not (Script.Source is
// hidden from the grid). Returns "" when the instance or property is missing; rbx_set_prop writes it back.
EMSCRIPTEN_KEEPALIVE
const char* rbx_get_prop(uintptr_t id, const char* name) {
	static std::string out;
	out.clear();
	RBX::Instance* node = (gDataModel && id && name) ? findInstance(gDataModel.get(), id) : NULL;
	if (!node) return out.c_str();
	try {
		RBX::Reflection::PropertyIterator it = node->findProperty(RBX::Name::lookup(std::string(name)));
		if (it != node->properties_end()) out = (*it).getStringValue();
	} catch (const std::exception& e) {
		gLastError = e.what();
	}
	return out.c_str();
}

// BrickColor picker (CRobloxControlColorSelector palette): BrickColor::colorPalette() as JSON [{"n":number,"name","rgb":"r,g,b"}].
EMSCRIPTEN_KEEPALIVE
const char* rbx_brickcolors() {
	static std::string out;
	out = "[";
	const std::vector<RBX::BrickColor>& pal = RBX::BrickColor::colorPalette();
	for (size_t i = 0; i < pal.size(); ++i) {
		G3D::Color3uint8 c = pal[i].color3uint8();
		char b[64];
		std::snprintf(b, sizeof(b), "%s{\"n\":%d,\"rgb\":\"%d,%d,%d\",\"name\":", i ? "," : "", pal[i].asInt(), c.r, c.g, c.b);
		out += b; jsonString(out, pal[i].name()); out += '}';
	}
	out += "]";
	return out.c_str();
}

// Edit > Undo / Redo: CRobloxDoc::handle_453670 / handle_4538b0 call ChangeHistoryService::unplay / play under the DataModel
// lock; the command captions come from handle_453750 / handle_453990 (queryUnplay / queryPlay, string 0x82 / 0x83).
// info: {"undo":"name"|null,"redo":"name"|null}; do: redo=0 undo, 1 redo; returns 1 on success.
EMSCRIPTEN_KEEPALIVE
const char* rbx_history_info() {
	static std::string out;
	out = "{\"undo\":null,\"redo\":null}";
	if (!gDataModel) return out.c_str();
	try {
		RBX::DataModel::Lock lock(gDataModel);
		RBX::ChangeHistoryService* h = gDataModel->create<RBX::ChangeHistoryService>();
		std::string u, r;
		bool cu = h->queryUnplay(u, 0), cr = h->queryPlay(r, 0);
		out = "{\"undo\":"; if (cu) jsonString(out, u); else out += "null";
		out += ",\"redo\":"; if (cr) jsonString(out, r); else out += "null";
		out += "}";
	} catch (const std::exception& e) {
		std::fprintf(stderr, "[rbx_history_info] %s\n", e.what());
	}
	return out.c_str();
}

// Team Create: while the NetworkClient joins, the ChangeHistoryService loses its provider (onServiceProvider: reset and
// disconnect, `enabled` stays true), so nothing is recorded afterwards and setEnabled(true) alone is a no-op. The page
// restarts it once connected (name NULL: setEnabled false, then true -> start()) and closes a waypoint after its Lua
// stand-ins for the refused verbs (name = verb, as their doIt's recordCameraHistory). Returns 1 on success.
EMSCRIPTEN_KEEPALIVE
int rbx_history_waypoint(const char* name) {
	if (!gDataModel) return 0;
	try {
		RBX::DataModel::Lock lock(gDataModel);
		RBX::ChangeHistoryService* h = gDataModel->create<RBX::ChangeHistoryService>();
		if (!h->getParent()) return 0;   // start() walks the provider (context) it was parented to
		if (!name) h->setEnabled(false);
		h->setEnabled(true);
		if (name && *name) h->commit(name);
		return 1;
	} catch (const std::exception& e) {
		gLastError = e.what();
		return 0;
	}
}

EMSCRIPTEN_KEEPALIVE
int rbx_history_do(int redo) {
	if (!gDataModel) return 0;
	gLastError.clear();
	try {
		RBX::DataModel::Lock lock(gDataModel);
		RBX::ChangeHistoryService* h = gDataModel->create<RBX::ChangeHistoryService>();
		if (redo) h->play(); else h->unplay();
		return 1;
	} catch (const std::exception& e) {
		gLastError = e.what();
		return 0;
	}
}

// File > Save: the place XML exactly as DataModel::save 00579c10 / CWorkspace::SaveToFile write it
// (recovered/WorkspaceSaveBrowser.cpp); the page downloads it as .rbxl.
EMSCRIPTEN_KEEPALIVE
const char* rbx_save_place() {
	static std::string out;
	gLastError.clear();
	out.clear();
	if (!gDataModel) return out.c_str();
	try {
		out = browserWritePlace(gDataModel.get());
	} catch (const std::exception& e) {
		gLastError = e.what();
		out.clear();
	}
	return out.c_str();
}

} // extern "C"

// Team Create presence (BrowserOgreRenderer.cpp): the Workspace's render camera, for projecting peer markers every frame.
const G3D::GCamera* tcWorkspaceCamera(RBX::DataModel* dm) { RBX::Workspace* ws = dm ? dm->getWorkspace() : NULL; return ws ? &ws->getGCamera() : NULL; }
