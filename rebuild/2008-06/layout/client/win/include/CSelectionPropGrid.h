// CSelectionPropGrid.h
// Declares CSelectionPropGrid.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include "CPropGrid.h"
#include <boost/shared_ptr.hpp>
namespace RBX { class Selection; class SelectionChanged; }

class CSelectionPropGrid : public CPropGrid,
                           public RBX::Listener<RBX::Selection, RBX::SelectionChanged> {
    DECLARE_DYNAMIC(CSelectionPropGrid)
public:
    CSelectionPropGrid() {}
    virtual ~CSelectionPropGrid();
    // INFERRED: name (openrbx 2007 VTable0x164 returns the selection pointer); 2008 slot 91 -> 004307b0 mov eax,[ecx+0x23c]; ret.
    virtual RBX::Selection* getSelection() { return selection.get(); }
    virtual void onEvent(const RBX::Selection*, RBX::SelectionChanged);
    void setSelection(RBX::Selection*);
    boost::shared_ptr<RBX::Selection> selection;
};
