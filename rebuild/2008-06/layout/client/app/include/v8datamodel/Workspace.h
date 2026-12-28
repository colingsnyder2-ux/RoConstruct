// Workspace.h
// The Workspace: the root of the 3D world, camera and current tool.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include "v8datamodel/RootInstance.h"
#include "v8datamodel/Stats.h"
#include "v8tree/Verb.h"
#include "script/Script.h"
#include "v8world/IMoving.h"
#include "gui/GuiEvent.h"
#include "util/RunStateOwner.h"
#include "util/ContentProvider.h"
#include "util/Profiling.h"
#include "util/UIEvent.h"

namespace RBX
{
	class MouseCommand;
	class Camera;
	class ModelInstance;
	class Decal;

	class DrawChanged
	{
	};

	class ToolChanged
	{
	};

	extern char sWorkspace[];
	class Workspace : public DescribedNonCreatable<Workspace, RootInstance, sWorkspace>,
					  public Service,
					  public GuiTarget,
					  public VerbContainer,
					  public IRenderableBucket,
					  public IMovingManager,
					  public IScriptOwner,
					  public Notifier<Workspace, DrawChanged>,
					  public Notifier<Workspace, ToolChanged>,
					  public Listener<RunService, Heartbeat>
	{
	private:
		boost::shared_ptr<Instance> statsItem;
		IDataState* dataState;
		bool arrowCameraControls;
		std::auto_ptr<MouseCommand> currentCommand;
		std::auto_ptr<MouseCommand> stickyCommand;
		UIEvent idleMouseEvent;
		int movementKeyRepeatCount;   // INFERRED type: Heartbeat onEvent 005a3470 post-increments it as the movement-key repeat count and stores 0
		bool isSimulating;
		std::set<Script*> pendingScripts;
		ScriptContext* scriptContext;
		bool inMouselookMode;
		mutable boost::shared_ptr<Camera> currentCamera;
		boost::shared_ptr<Camera> cameraTemplate;
		double exeLoadTime, exeParseTime, exeJoinTime;
		friend class DataModel;   // INFERRED: DataModel::loadContent 00579db0 stores the load/parse/join times into these three fields (donor: public exeLoadTime/exeParseTime/exeJoinTime)
	public:
		// INFERRED names: the load times written by DataModel::loadContent (005a00f0, 005a0100, 005a0110, 005a0120).
		double getSyncHttpGetTime() const { return exeLoadTime; }
		double getXmlLoadTime() const { return exeParseTime; }
		double getJoinAllTime() const { return exeJoinTime; }
		double getTotalLoadTime() const { return exeJoinTime + exeParseTime + exeLoadTime; }
	private:
		// INFERRED (analog name; registry placeholder func_005a5710, 369 B): called first by setImageServerView 005a5890
		// and render3dAdorn 005a59e0; keeps currentCamera (+0x3fc) a descendant, else finds/creates a Camera child
		// and calls setCamera 005a5200 (the donor getCamera body).
		void verifyCamera();
	public:
		boost::scoped_ptr<Profiling::CodeProfiler> profileWorkspaceStep;
		boost::scoped_ptr<Profiling::CodeProfiler> profileWorkspaceStepInner;
		boost::scoped_ptr<Profiling::CodeProfiler> profileWorkspaceAssemble;
		boost::scoped_ptr<Profiling::CodeProfiler> profileRunServiceStepped;
		boost::scoped_ptr<Profiling::CodeProfiler> profileRunServiceHeartbeat;
		int imageServerViewHack;

	public:
		static bool showWorldCoord;
		static bool showHashGrid;
	  
	private:
		virtual bool askAddChild(const Instance* instance) const;
		virtual void onChildChanged(Instance* instance, const PropertyChanged& event);
		virtual void onDescendentAdded(Instance* instance);
		virtual void onDescendentRemoving(const boost::shared_ptr<Instance>& instance);
		virtual void onServiceProvider(const ServiceProvider* oldProvider, const ServiceProvider* newProvider);
	public:
		void setCursor(Adorn*);
		virtual void render2d(Adorn* adorn);
		virtual void render3dAdorn(Adorn* adorn);
		virtual void render3dSelect(Adorn* adorn, SelectState selectState)
		{
			return;
		}
	private:
		virtual IScriptOwner* scriptShouldRun(Script*);
		virtual void runScript(Script* script, ScriptContext* context);
		virtual void releaseScript(Script* script);
		virtual Extents computeCameraOwnerExtents()
		{
			return getExtentsWorld();
		}
		virtual void cameraMoved()
		{
			raiseDrawChanged();
		}
		virtual void onExtentsChanged() const
		{
			ModelInstance::onExtentsChanged();
			raiseDrawChanged();
		}
		virtual void onEvent(const RunService*, Heartbeat);
	public:
		Workspace(IDataState* dataState);
		virtual ~Workspace();
		// INFERRED: 005a05c0, placeholder name (identity tier), body byte-proved
		Camera* getCurrentCamera() const;   // INFERRED: reads currentCamera (+0x3fc, shared_ptr<Camera> px), proved against 005a05c0 asm
	public:
		World* getWorld() const
		{
			return world.get();
		}
		void update(); // 005a0e30
		IDataState& getDataState() const
		{
			return *dataState;
		}
		MouseCommand* getCurrentMouseCommand()
		{
			RBXASSERT(currentCommand.get());
			return currentCommand.get();
		}
		MouseCommand* peekMouseCommand() { return currentCommand.get(); }   // INFERRED: 0057a6c0 reads +0x3b0 without the RBXASSERT of getCurrentMouseCommand
		void cancelMouseCommand();
		void setMouseCommand(MouseCommand* newMouseCommand);
		void setDefaultMouseCommand();
		void setNullMouseCommand();
		// INFERRED: name (later Roblox Workspace::startDecalDrag). 005a3d40 (205 B, registry placeholder func_005a3d40):
		// Selection::setSelection 00567770 on the decal, then setMouseCommand 005a1fc0(new DecalTool 005a19f0);
		// called by RootInstance::insertInstances 005911d0 for an inserted Decal in INSERT_TO_3D_VIEW mode.
		void startDecalDrag(Decal* decal);
		bool getInMouselookMode()
		{
			return inMouselookMode;
		}
		void setInMouselookMode(bool);
		virtual const G3D::GCamera& getGCamera() const;
		virtual Camera* getCamera() const;
		void setCamera(Camera* value);
		void setImageServerView(const G3D::Rect2D& viewPortRect);
		void zoomToExtents();
		void onWrapMouse(const G3D::Vector2&);
		virtual GuiResponse process(const GuiEvent&);
		void selectAll();
		boost::shared_ptr<ModelInstance> group(std::vector<boost::shared_ptr<Instance> >::const_iterator,
		                                      std::vector<boost::shared_ptr<Instance> >::const_iterator);
	private:
		void handleFallenParts(const G3D::Array<boost::shared_ptr<PartInstance>>& fallenParts);
	public:
		void start();
		void stop();
		void reset();
		float step(float timeInterval, int n);   // INFERRED: exe signature step(float dt, int) = ?step@Workspace@RBX@@QAEMMH@Z (005a2580; int forwarded to World::step); was step(float)
		void setThrottleEnabled(bool value);
		void joinAllHack();
		void insertItems(XmlElement* root, std::vector<boost::shared_ptr<Instance>>& instances, InsertMode insertMode, PromptMode promptMode);
		boost::shared_ptr<const std::vector<boost::shared_ptr<Instance>>> insertContent(ContentId contentId);
		void insertContent(ContentId contentId, std::vector<boost::shared_ptr<Instance>>& items, InsertMode insertMode, PromptMode promptMode);
		void makeJoints(boost::shared_ptr<const std::vector<boost::shared_ptr<Instance>>> instances);
		void breakJoints(boost::shared_ptr<const std::vector<boost::shared_ptr<Instance>>> instances);
		void raiseDrawChanged() const
		{
			Notifier<Workspace, DrawChanged>::raise(DrawChanged());
		}

	public:
		static Instance* findTopInstance(Instance*);
		static Workspace* findWorkspace(const Instance* context);
		static Workspace* getMyWorkspaceFast(const Instance* context);
		static World* getWorldIfInWorkspace(const Instance* context);
		static Workspace* getWorkspaceIfInWorkspace(const Instance* context);
		static bool contextInWorkspace(const Instance* context);
		static World* getMyWorldFast(const Instance* context);
	public:
		void sub_005a0e30();   // INFERRED: 005a0e30, placeholder name (identity tier), body byte-proved (Inferred_005a0e30.cpp)
	};
	
	class WorkspaceStatsItem : public Stats::Item
	{
	public:
		WorkspaceStatsItem(const Workspace*, const World*, const RunService*);   // 005a5c90; create<WorkspaceStatsItem> 005a6620 passes three arguments
	};
}
