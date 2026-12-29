// CRobloxDoc.h
// Declares CRobloxDoc.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include "VerbBinder.h"
#include <memory>
#include <string>
#include <vector>
#include <boost/scoped_ptr.hpp>
#include <boost/shared_ptr.hpp>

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

#include "v8tree/Verb.h"
class ExitCommand : public RBX::Verb {
    CRobloxDoc* doc;
public:
    ExitCommand(CRobloxDoc* doc, RBX::VerbContainer* container)
        : Verb(container, "Exit"), doc(doc) {}
    virtual bool isEnabled() const { return true; }
    virtual void doIt(RBX::IDataState*);
};
