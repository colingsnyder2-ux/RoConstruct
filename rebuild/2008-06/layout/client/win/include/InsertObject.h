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

#include <afxwin.h>

namespace RBX { class Decal; }

class InsertDecal : public RBX::EditSelectionVerb {
    RBX::Instance* getTarget() const;
public:
    InsertDecal(RBX::DataModel*, const char*);
    virtual bool isEnabled() const;
    virtual void doIt(RBX::IDataState*);
protected:
    virtual boost::shared_ptr<RBX::Decal> createInstance();
    const CString& prepareImage(const CString&);
};

class InsertTexture : public InsertDecal {
public:
    InsertTexture(RBX::DataModel* dm) : InsertDecal(dm, "InsertTexture") {}
protected:
    virtual boost::shared_ptr<RBX::Decal> createInstance();
};
