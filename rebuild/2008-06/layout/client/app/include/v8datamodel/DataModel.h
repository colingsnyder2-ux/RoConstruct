// DataModel.h
// Declares DataModel, Lock.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include "v8tree/Service.h"
#include "v8tree/VerbContainer.h"
#include "v8tree/Verb.h"
#include <string>

namespace RBX {
// INFERRED: reconstructed from the authentic util/Evaluator.h declaration in
// work/libcache/rbxgs/50727/v8datamodel__DataModel.cpp.i.
class __declspec(novtable) Evaluator {
public:
    virtual std::string evaluate(const std::string& valueName) const = 0;
};
}
#include <boost/shared_ptr.hpp>
#include <boost/thread/recursive_mutex.hpp>
#include <string>
#include <vector>

namespace RBX {
class DataModel;
class LocalBackpack;
class Workspace;
class RunService;
class RunTransition;
class StarterPackService;
class GuiRoot;
class GuiTarget;
class IMetric;
class Selection;
class ContentId;
class Adorn;
class Region2;
class GuiEvent;
class GuiResponse;
class UIEvent;
extern const char sDataModel[];

// Inactive candidate: RTTI, constructor and recovered 0057a1b0 source define
// these bases and members. Complete virtual methods and lifetimes remain open.
class DataModel : public DescribedNonCreatable<DataModel, ServiceProvider, sDataModel>,
                  public VerbContainer, public IDataState, public Evaluator,
                  public Listener<RunService, RunTransition> {
public:
    class Lock {
        boost::shared_ptr<boost::recursive_mutex> mutex;
        boost::recursive_mutex::scoped_lock* lock;
        void doLock(const DataModel*);
    public:
        explicit Lock(const DataModel*);
        explicit Lock(boost::shared_ptr<const DataModel>);
        ~Lock();
    };

    // INFERRED: 0057be10 (bound as "HttpPost"(url, data, synchronous) by the initializer 007f3570); signature from the descriptor type
    // BoundFuncDesc<DataModel, std::string(std::string, std::string, bool), 3>.
    std::string httpPost(std::string url, std::string data, bool synchronous);
    // INFERRED: 0057bc00 (bound as "HttpGet"(url, synchronous) by the initializer 007f3530).
    std::string httpGet(std::string url, bool synchronous);
    static std::string doHttpGet(std::string url);   // 00575060 (INFERRED access: CA = private static)
    static std::string doHttpPost(std::string url, std::string data);   // 00575120

    boost::shared_ptr<LocalBackpack> localBackpack;
    boost::shared_ptr<Workspace> workspace;
    boost::shared_ptr<RunService> runService;
    boost::shared_ptr<StarterPackService> starterPackService;
    boost::shared_ptr<GuiRoot> guiRoot;
    boost::shared_ptr<GuiRoot> guiHooks;
    GuiTarget* guiTarget;
    bool forceArrowCursor;
    std::string uiMessage;
    int drawId;
    IMetric* tempMetric;
    bool dirty;
    bool renderEnabled;
    boost::shared_ptr<boost::recursive_mutex> mutex;

    DataModel();   // 0057b9f0 (DataModelCtor2008.cpp)
    bool isRunState() const;   // 00575820, INFERRED name: forwards to RunService (donor RunService::isRunState has this test)
    virtual void onChildAdded(Instance*);   // 00575750 (DataModelEvents2008.cpp)
    virtual void onEvent(const RunService*, RunTransition);   // 00575840 (Listener<RunService, RunTransition> override)
    // INFERRED: 0057ad70 donor destructor and DataModel RTTI/vtable evidence.
    virtual ~DataModel();
    virtual void setDirty(bool value) { dirty = value; }
    virtual bool isDirty() const { return dirty; }
    // INFERRED: 00575d90 signature in the authentic DataModel declaration.
    virtual std::string evaluate(const std::string& valueName) const;
    Workspace* getWorkspace() const { return workspace.get(); }
    GuiRoot* getGuiRoot() const { return guiRoot.get(); }
    double getGameTime() const;
    double getFrameRate() const;
    double getDutyCycle() const;
    void step(float dt);        // 00578e50 (INFERRED name: per-heartbeat step; profile mark, doStep, camera and backpack heartbeats)
    void doStep(float dt);      // 00578ca0 (INFERRED name: profiled workspace and run-service sub-steps)
    void close();               // 00575270 (INFERRED name: bound as "Close" by 007f35e0; runs the Exit verb)
    void clearContents();
    // INFERRED: 00579db0 (bound as "Load"(url) by the initializer 007f34d0); name from the rbxgs donor unit.
    void loadContent(ContentId contentId);
    // INFERRED: names of the inline setters bound as "SetMessage" 00574f10 / "ClearMessage" 00574f60 / "SetMessageBrickCount" 00574f80.
    void setUiMessage(std::string message) { uiMessage = message; }
    void clearUiMessage() { uiMessage = ""; }
    void setUiMessageBrickCount() { uiMessage = "[[[progress]]]"; }
    // INFERRED: 00579c10 authentic save(ContentId) declaration and call shape.
    void save(ContentId contentId);
    // INFERRED: 00579f70 (DataModelGetObjectsFunctions) returns the loaded instances by ContentId.
    boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > get(ContentId contentId);
    void buildGui(Adorn* adorn);   // INFERRED: 005756e0 (DataModelGui)
    void renderPass2d(Adorn* adorn, IMetric* metric);   // 0057a1b0 (AutoRecover_0057a1b0.cpp; called by CRobloxWnd::doRender 0045e3f0)
    void renderPass3dAdorn(Adorn* adorn);   // INFERRED name: 0057a6c0, called after renderPass2d by CRobloxWnd::doRender 0045e3f0 / run 0045bc80
    void buildClientRegion(Region2& region); // 00578c20
    // INFERRED: 00575ba0 authentic processEvent(const UIEvent&) from the openrbx donor DataModel.cpp (ret 4, this = DataModel*).
    void processEvent(const UIEvent& event);
    void processInputEvent(const UIEvent& event);     // INFERRED: name; forwards to processEvent, then asks for a redraw while not running
    // INFERRED: 00579c10 passes this ? getContentProvider() : 0 as the first argument of the
    // 2008-06 TextXmlWriterWithEmbeddedContent(RBX::ContentProvider*, std::ostream&) constructor;
    // the selected image resolves the direct call to 0x41eea0.
    ContentProvider* getContentProvider();
    void initializeContents(bool);
    boost::shared_ptr<boost::recursive_mutex> getMutex() const;
    static boost::shared_ptr<boost::recursive_mutex> getMutex(Instance*);
    static boost::shared_ptr<DataModel> createDataModel(bool);
    static void closeDataModel(boost::shared_ptr<DataModel>, bool);
private:
    // INFERRED: 00575890 analog and authentic private processAccelerators declaration.
    GuiResponse processAccelerators(const GuiEvent& event);
protected:
    // INFERRED: 0057b040/0057b070 vtable overrides (slots 5-6)
    virtual void onDescendentAdded(Instance* instance);
    virtual void onDescendentRemoving(const boost::shared_ptr<Instance>& instance);
    // INFERRED: 0057b630 target vtable slot and authentic onChildChanged signature.
    virtual void onChildChanged(Instance* instance, const PropertyChanged& event);
};
}
