// =============================================================================
// DataModel__DataModelRecovery_00578ef0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/DataModel__DataModelRecovery_00578ef0.cpp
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

#include "v8datamodel/DataModel.h"
#include "util/RunStateOwner.h"

// Recovery views for EXTERNAL call targets only. RBX::DataModel itself is the
// authentic header class below. Names of external methods are provisional;
// identity/references are proven by the prover against the original image.
namespace {
struct WorkspaceView {
    void setMouseCommand(void*);
    void clearMouseCommand();
    void setBoundCommand(void*);
};
struct InstanceView {
    void clear();
    void reset();
    void stop();
    void finish();
};
struct ScriptView {
    // INFERRED: target passes LEA of +0x14 as the first dispatcher argument.
    char pad[0x14];
    int dispatchTag;
    void finish();
};
struct DispatcherView {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void dispatch(void*, const bool&);
};
struct DataModelViews {
    InstanceView* getFirst();
    InstanceView* getSecond();
    InstanceView* getThird();
    InstanceView* getFourth();
    ScriptView* getLast();
};
extern DispatcherView* dispatcher;
}

namespace RBX
{
void DataModel::clearContents()
{
    ((WorkspaceView*)workspace.get())->setMouseCommand(0);
    ((WorkspaceView*)workspace.get())->clearMouseCommand();
    ((WorkspaceView*)workspace.get())->setBoundCommand(0);
    ((InstanceView*)starterPackService.get())->clear();

    DataModelViews* self = (DataModelViews*)this;
    if (InstanceView* p = self->getFirst())
        p->clear();
    if (InstanceView* p = self->getSecond())
        p->reset();
    if (InstanceView* p = self->getThird())
        p->stop();
    if (InstanceView* p = self->getFourth())
        p->clear();
    if (ScriptView* p = self->getLast())
    {
        p->finish();
        struct Pair { void* v; bool f; } pr = { &p->dispatchTag, false };
        void* value = pr.v;
        bool flag = pr.f;
        dispatcher->dispatch(value, flag);
    }
}

DataModel::~DataModel()
{
    if (runService)
        runService->Notifier<RunService, RunTransition>::removeListener(this);
}
}
