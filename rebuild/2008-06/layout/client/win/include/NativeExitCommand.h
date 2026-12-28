// NativeExitCommand.h
// Declares ExitCommand.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
class ExitCommand : public RBX::Verb {
    CRobloxDoc* doc;
public:
    ExitCommand(CRobloxDoc* doc, RBX::VerbContainer* container)
        : Verb(container, "Exit"), doc(doc) {}
    virtual bool isEnabled() const { return true; }
    virtual void doIt(RBX::IDataState*);
};
