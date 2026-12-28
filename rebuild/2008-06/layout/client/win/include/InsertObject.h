// InsertObject.h
// Declares InsertObject, InsertService.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include "StandardVerbs.h"

class InsertObject : public RBX::RunStateVerb {
    RBX::Instance* target() const;
public:
    InsertObject(RBX::DataModel*);
    virtual bool isEnabled() const;  // INFERRED: vtable slot 2 0041f9a0 = target() != NULL (neg/sbb/neg)
    virtual void doIt(RBX::IDataState*);
};

class InsertService : public RBX::RunStateVerb {
public:
    InsertService(RBX::DataModel*);
    virtual void doIt(RBX::IDataState*);
};
