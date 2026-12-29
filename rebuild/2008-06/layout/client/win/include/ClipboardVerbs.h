// ClipboardVerbs.h
// Declares CutVerb, CopyVerb, PasteVerb.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)

#pragma once
#include <afxwin.h>
#include "StandardVerbs.h"

class ClipboardObject {};
class CutVerb : public RBX::DeleteSelectionVerb, public ClipboardObject {
public:
    CutVerb(RBX::DataModel*);
    virtual void doIt(RBX::IDataState*);
};
class CopyVerb : public RBX::EditSelectionVerb, public ClipboardObject {
public:
    CopyVerb(RBX::DataModel*);
    virtual ~CopyVerb() {}
    virtual void doIt(RBX::IDataState*);
};
class PasteVerb : public RBX::Verb, public ClipboardObject {
    RBX::DataModel* dataModel;
    const bool pasteInto;
public:
    PasteVerb(RBX::DataModel*, bool);
    virtual bool isEnabled() const;
    virtual void doIt(RBX::IDataState*);
};

inline UINT getClipboardFormat()
{
    static UINT format = ::RegisterClipboardFormatA("Roblox");
    return format;
}
