// =============================================================================
// Selection.h
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/include/v8datamodel/Selection.h
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#pragma once
#include "v8tree/Service.h"
#include "v8world/Controller.h"
#include "v8datamodel/SelectionChanged.h"
#include <algorithm>
#include <boost/get_pointer.hpp>

namespace RBX
{
class __declspec(novtable) ISelectionBase {
    friend class Selection;
    virtual void onSelectionChanged(const SelectionChanged&) = 0;
};
extern const char sSelection[]; // 2008 RTTI names mangle the template arg as 3QBDB (const char[], .rdata), see ??_R0 Described<...>

class Selection : public DescribedCreatable<Selection, Instance, sSelection>,
                  public Notifier<Selection, SelectionChanged>,
                  public Service,
                  public Listener<Instance, AncestorChanged> {
public:
    CopyOnWrite<std::vector<boost::shared_ptr<Instance> > > selection;
    std::vector<ISelectionBase*> filteredSelections;
    Selection();                                                // 00568180
    virtual ~Selection();                                       // 00566f00
    size_t size() const { return selection->size(); }
    boost::shared_ptr<Instance> front() const;
    boost::shared_ptr<Instance> back() const;
    void clearSelection();
    void addToSelection(Instance*);
    bool isSelected(const Instance*) const;                     // 00424eb0
    void removeFromSelection(const Instance*);                  // 00567c10
    void setSelection(Instance*);                               // 00567770
    std::vector<boost::shared_ptr<Instance> >::const_iterator begin() const; // 00413d10
    std::vector<boost::shared_ptr<Instance> >::const_iterator end() const;   // 00413d40
    void removeFilteredSelection(ISelectionBase*);              // 005670f0
    void addFilteredSelection(ISelectionBase*);                 // 00567180
    void toggleSelection(Instance*);                            // 00567210
    void raiseAdded(boost::shared_ptr<Instance>);               // 00566ba0
    void raiseRemoved(boost::shared_ptr<Instance>);             // 00566d50
    virtual void onEvent(const Instance*, AncestorChanged);     // 005682e0 (Listener<Instance, AncestorChanged>)
    boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > getSelection2() { return selection.read(); }
    template<class Iterator> void setSelection(Iterator first, Iterator last) {
        clearSelection();
        for (; first != last; first++) addToSelection(boost::get_pointer(*first));
    }
    void setSelection(boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > value) {
        setSelection(value->begin(), value->end());
    }
};

#ifndef __LAYOUT_OVERLAY__ // util/Object.inl covers a class without a name
template<>
const Name& NonFactoryProduct<Instance, static_cast<const char*>(0)>::className();
template<>
const Name& NonFactoryProduct<Instance, static_cast<const char*>(0)>::getClassName() const;
#endif

template<class T>
class FilteredSelection : public NonFactoryProduct<Instance, static_cast<const char*>(0)>,
                          public Service, public ISelectionBase {
    friend class CanNotSelectCommand;
    friend class UngroupSelectionVerb;
    boost::shared_ptr<Selection> rootSelection;
    std::vector<T*> filteredSelection;
public:
    FilteredSelection() { Instance::setName("FilteredSelection"); }
    virtual ~FilteredSelection() {
        if (rootSelection) rootSelection->removeFilteredSelection(this);
    }
    virtual void onAncestorChanged(const AncestorChanged& event) {
        Instance::onAncestorChanged(event);
        if (!rootSelection) {
            rootSelection = shared_from<Selection>(ServiceProvider::create<Selection>(event.newParent));
            if (rootSelection) {
                for (std::vector<boost::shared_ptr<Instance> >::const_iterator it = rootSelection->selection->begin();
                     it != rootSelection->selection->end(); ++it) {
                    T* item = dynamic_cast<T*>(it->get());
                    if (item) filteredSelection.push_back(item);
                }
                rootSelection->addFilteredSelection(this);
            }
        }
    }
    T* findFirst(bool (*predicate)(T*));
    T* findDifferent(Controller::ControllerType);
    size_t size() const { return filteredSelection.size(); }
    const std::vector<T*>& items() const { return filteredSelection; }
    T* front() { return filteredSelection.empty() ? NULL : filteredSelection.front(); }
    virtual void onSelectionChanged(const SelectionChanged& event) {
        T* added = dynamic_cast<T*>(event.addedItem.get());
        if (added) filteredSelection.push_back(added);
        Instance* removed = event.removedItem.get();
        if (removed) {
            typename std::vector<T*>::iterator it = std::find(filteredSelection.begin(), filteredSelection.end(), removed);
            if (it != filteredSelection.end()) filteredSelection.erase(it);
        }
    }
};
}
