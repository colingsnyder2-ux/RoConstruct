// CPropGrid.h
// Declares CPropGrid, CSelectionPropGrid, CDataModelPropGrid, and CSettingsPropGrid.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include <XTToolkitPro.h>
#include "util/Events.h"
#include <boost/thread/recursive_mutex.hpp>
#include <map>
#include <set>
#include "SelectionGroup.h"
#include <boost/shared_ptr.hpp>
#include "ActiveDocView.h"

#ifndef _XTP_EXCLUDE_CALENDAR
#define _XTP_EXCLUDE_CALENDAR // only the one Calendar TU needs xtp_wm_* initializers
#endif

namespace RBX { class DataModel; class Instance; class PropertyChanged; class Name;
namespace Reflection { class PropertyDescriptor; } }

// Inactive typed storage recovery. Pointer-container payload identities,
// field names and complete message/virtual ABI remain under verification.
class CPropGrid : public CXTPPropertyGrid,
                  public RBX::Listener<RBX::Instance, RBX::PropertyChanged> {
    DECLARE_DYNAMIC(CPropGrid)
    DECLARE_MESSAGE_MAP()
public:
    class Item {
    public:
        virtual void update(RBX::SelectionGroup*) = 0;
        std::vector<const RBX::Reflection::ClassDescriptor*> classes;
        CPropGrid* grid;
        Item(const RBX::Reflection::PropertyDescriptor*, CPropGrid*);
        void addClass(const RBX::Reflection::ClassDescriptor*);
    };
    CPropGrid();
    virtual ~CPropGrid();
    virtual void onEvent(const RBX::Instance*, RBX::PropertyChanged);
    void addInstance(boost::shared_ptr<RBX::Instance>);
    void removeInstance(boost::shared_ptr<RBX::Instance>);
    void requestUpdate()
    {
        boost::recursive_mutex::scoped_lock lock(mutex);
        if (!posted) {
            if (m_hWnd) PostMessage(WM_USER + 101);
            posted = true;
        }
    }
    afx_msg int OnCreate(LPCREATESTRUCT);
    afx_msg LRESULT OnUpdate(WPARAM, LPARAM);
    template<class Editor> void addItem(Editor*);
    CXTPPropertyGridItem* getCategory(const RBX::Name&);
    void rebuild(const RBX::Reflection::ClassDescriptor*);
    virtual void addProperty(const RBX::Reflection::ClassDescriptor*, const RBX::Reflection::PropertyDescriptor*);
    boost::recursive_mutex mutex;
    RBX::DataModel* dataModel;
    std::vector<Item*> items;
    std::map<const RBX::Reflection::PropertyDescriptor*, Item*> propertyItems;
    std::map<void*, void*> itemProperties;
    bool posted;
    bool dirty;
    std::set<Item*> pendingItems;
    RBX::SelectionGroup groups;
};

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

class CDataModelPropGrid : public CSelectionPropGrid, public ActiveDocView {
    DECLARE_DYNAMIC(CDataModelPropGrid)
public:
    CDataModelPropGrid();
    virtual void update(boost::shared_ptr<RBX::DataModel>, boost::shared_ptr<RBX::DataModel>);
};

// RTTI vtables 0081c174/0081c168/0081c15c: no own CRuntimeClass; every slot equals CSelectionPropGrid's except
// primary slot 90 (+0x168, data word 0081c2dc), the CPropGrid::addProperty 00440e30 slot, which holds the override
// 00467000 (CSettingsPropGridProperties.cpp). Its scalar deleting destructor folds into 004307c0. Constructed
// inline in 00466e10 (CPropGrid ctor 00442b20, shared_ptr at +0x23c/+0x240 zeroed, own vtables),
// destroyed through ~CSelectionPropGrid 00430700: no members beyond CSelectionPropGrid (0x244).
class CSettingsPropGrid : public CSelectionPropGrid {
public:
    virtual void addProperty(const RBX::Reflection::ClassDescriptor*,
                             const RBX::Reflection::PropertyDescriptor*); // 00467000, primary slot 90
};
