// CRobloxDoc.h
// Declares CRobloxDoc, VerbBinder, ExitCommand, and active-document/base-URL helpers.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include <afxwin.h>
#include <map>
#include <memory>
#include <string>
#include <vector>
#include <boost/scoped_ptr.hpp>
#include <boost/shared_ptr.hpp>
#include "v8tree/Verb.h"
#include <afxstr.h>

namespace RBX { class Name; }

// Original RTTI: VerbBinder<CRobloxDoc, CDocument> and
// VerbBinder<CRobloxView, CView>. Native command routing 00451690 and
// view initialization 0045a4a0 establish unsigned command-ID -> Name* entries.
// Not active until the containing classes and routing definitions are recovered.
// Binder 004598f0 passes its UINT command parameter directly to map::find.
template<class Derived> struct VerbCommandKey { typedef UINT type; };
class CRobloxView;
template<> struct VerbCommandKey<CRobloxView> { typedef UINT type; };

template<class Derived, class Base>
class VerbBinder : public Base {
protected:
    std::map<typename VerbCommandKey<Derived>::type, const RBX::Name*> commandNames;

public:
    VerbBinder() : Base() {}
    virtual BOOL OnCmdMsg(UINT, int, void*, AFX_CMDHANDLERINFO*);
};

class XmlElement;
class CWorkspace;
namespace RBX { class Verb; class VerbContainer; class DataModel; struct StandardVerbs; }

// The document of one open place. Native constructor
// 00451ac0, destructor 00451940, run/stop 00455820/00455580 and command setup
// 00451b60 establish these storage and ownership boundaries without padding.
class CRobloxDoc : public VerbBinder<CRobloxDoc, CDocument> {
    DECLARE_DYNCREATE(CRobloxDoc)

public:
    // The owning pointer ABI is proven; auto_ptr spelling is a codegen choice.
    std::auto_ptr<XmlElement> savedState;
    std::vector<RBX::Verb*> ownedVerbs;
    boost::scoped_ptr<RBX::StandardVerbs> standardVerbs;
    CWorkspace* workspace;

    CRobloxDoc();
    virtual ~CRobloxDoc();
    void bindExisting(UINT, RBX::Verb*);
    void bindOwned(UINT, RBX::Verb*);
    void initializeCommands();
    int loadFile(std::string);
    int loadFromString(std::string);
    void OnUpdateAlwaysEnable(CCmdUI*);
    // INFERRED: message handler names follow the command's menu or toolbar text.
    void OnFileSaveSelectionAsModel();
    void OnUpdateHasSelection(CCmdUI*);
    void OnEditUndo();
    void OnUpdateEditUndo(CCmdUI*);
    void OnEditRedo();
    void OnUpdateEditRedo(CCmdUI*);
    void OnFilePublishAsPlace();
    void OnFilePublishSelectionToRoblox();
    void OnExecuteCommandLine(NMHDR*, LRESULT*);
    void OnRunPause();
    void OnUpdateRunPause(CCmdUI*);
    void OnRunReset();
    void OnUpdateRunReset(CCmdUI*);
    void OnRunRun();
    void OnUpdateRunRun(CCmdUI*);
    void OnUpdateIndicatorGameTime(CCmdUI*);
    void OnUpdateIndicatorFps(CCmdUI*);
    void OnUpdateIndicatorDutyCycle(CCmdUI*);
    void OnUpdateToolsGc(CCmdUI*);
    void OnToolsGc();
    void OnUpdateScriptThreads(CCmdUI*);
    void OnUpdateScriptMemory(CCmdUI*);
    void OnToolsExecuteScript();
    void OnInsertLDrawFile();
    void OnInsertIntoFromFile();
    void OnToolsReportAbuse();
    void OnUpdateToolsReportAbuse(CCmdUI*);
    void OnToolsTestPlaySolo();
    void OnToolsTestStartServer();
    void OnToolsTestStartPlayer();
    boost::shared_ptr<RBX::DataModel> getDataModel();
    RBX::VerbContainer* getVerbContainer();
    virtual void SetTitle(LPCTSTR);
    virtual BOOL IsModified();
    virtual void SetModifiedFlag(BOOL = TRUE);
    virtual void DeleteContents();
    virtual BOOL OnNewDocument();
    virtual BOOL OnOpenDocument(LPCTSTR);
    virtual BOOL OnSaveDocument(LPCTSTR);
    virtual void OnCloseDocument();
    virtual BOOL SaveModified();
    virtual BOOL DoSave(LPCTSTR, BOOL = TRUE);

    DECLARE_MESSAGE_MAP()
};

class ExitCommand : public RBX::Verb {
    CRobloxDoc* doc;
public:
    ExitCommand(CRobloxDoc* doc, RBX::VerbContainer* container)
        : Verb(container, "Exit"), doc(doc) {}
    virtual bool isEnabled() const { return true; }
    virtual void doIt(RBX::IDataState*);
};

CString applicationBaseUrl();

class CRobloxDoc;
extern CRobloxDoc* activeRobloxDoc; // 0096c238
void setActiveDocument(bool active, CRobloxDoc* document); // 00405aa0
