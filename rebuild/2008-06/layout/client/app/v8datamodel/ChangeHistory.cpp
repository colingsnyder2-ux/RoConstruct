// =============================================================================
// ChangeHistory.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/ChangeHistory.cpp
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

#include "v8datamodel/ChangeHistoryService.h"
#include "v8datamodel/HistoryRecord.h"
#include <stdexcept>

namespace {
class RestoreFlag {
    bool& value;
    bool previous;
public:
    explicit RestoreFlag(bool& flag) : value(flag), previous(flag) { value = true; }
    ~RestoreFlag() { value = previous; }
};
}

void RBX::ChangeHistoryService::play()
{
    if (playing) throw std::runtime_error("ChangeHistoryService is currently playing");
    if (!enabled) throw std::runtime_error("ChangeHistoryService is disabled");
    if (forward == history.end()) throw std::runtime_error("Attempt to play beyond change history");
    RestoreFlag restore(playing);
    (*forward)->play();
    backward = forward;
    ++forward;
}

void RBX::ChangeHistoryService::unplay()
{
    if (playing) throw std::runtime_error("ChangeHistoryService is currently playing");
    if (!enabled) throw std::runtime_error("ChangeHistoryService is disabled");
    if (backward == history.begin()) throw std::runtime_error("Attempt to unplay before the change history");
    RestoreFlag restore(playing);
    (*backward)->unplay();
    forward = backward;
    --backward;
}

#include <algorithm>
#include <boost/bind.hpp>

namespace {
RBX::HistoryItem* findHistoryItem(RBX::HistoryRecord* record, RBX::Instance* key)
{
    RBX::HistoryRecord::iterator found = record->find(key);
    return found != record->end() ? &found->second : NULL;
}
}

RBX::HistoryItem::HistoryItem() : kind(0) {}

void RBX::HistoryItem::mergeProperty(
    const std::pair<const Reflection::PropertyDescriptor*, Reflection::Value>& property)
{
    properties[property.first] = property.second;
}

bool RBX::HistoryRecord::empty()
{
    iterator last = end();
    for (iterator it = begin(); it != last; ++it) {
        if (it->second.kind != 0) return false;
    }
    return true;
}

void RBX::HistoryRecord::merge(HistoryRecord* source)
{
    iterator last = source->end();
    for (iterator it = source->begin(); it != last; ++it) {
        const HistoryItem& value = it->second;
        HistoryItem* destination = findHistoryItem(this, value.object.get());
        if (destination) {
            if (value.kind == 3) {
                Instance* key = value.object.get();
                erase(find(key));
            } else {
                if (value.parent) destination->parent = value.parent;
                std::for_each(value.properties.begin(), value.properties.end(),
                              boost::bind(&HistoryItem::mergeProperty, destination, _1));
            }
        } else {
            Instance* key = value.object.get();
            (*this)[key] = value;
        }
    }
}

void RBX::ChangeHistoryService::commit(const char* name)
{
    if (enabled) {
        prepare();
        if (current && !current->empty()) {
            current->name = name;
            history.push_back(current);
            forward = history.end();
            backward = ++history.end();
            current = new HistoryRecord(this);
        }
    }
}

void RBX::ChangeHistoryService::prepare()
{
    if (enabled) {
        if (forward != history.end()) {
            history.erase(forward, history.end());
            forward = history.end();
            backward = --history.end();
        }
        while (history.size() > 10) mergeFirst();
    }
}

void RBX::ChangeHistoryService::mergeFirst()
{
    std::list<HistoryRecord*>::iterator it = history.begin();
    ++it;
    (*history.begin())->merge(*it);
    if (backward == it) --backward;
    if (forward == it) ++forward;
    delete *it;
    history.erase(it);
}

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class boost::_bi::value<RBX::HistoryItem *>;
template class boost::_mfi::mf1<void,RBX::HistoryItem,std::pair<RBX::Reflection::PropertyDescriptor const *,RBX::Reflection::Value> const &>;
template class std::allocator<std::pair<RBX::Instance * const,RBX::HistoryItem> >;
template class std::allocator<std::pair<RBX::Reflection::PropertyDescriptor const * const,RBX::Reflection::Value> >;

RBX::ChangeHistoryService::ChangeHistoryService()
    : DescribedCreatable<ChangeHistoryService, Instance, sChangeHistoryService>("ChangeHistoryService"),
      current(NULL), playing(false), enabled(false)
{
}

RBX::ChangeHistoryService::~ChangeHistoryService()
{
    delete current;
}

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class std::_Container_base_aux_alloc_real<std::allocator<RBX::HistoryRecord *> >;
template class std::_Container_base_aux_alloc_real<std::allocator<std::pair<RBX::Instance * const,RBX::HistoryItem> > >;
template class std::_Container_base_aux_alloc_real<std::allocator<std::pair<RBX::Reflection::PropertyDescriptor const * const,RBX::Reflection::Value> > >;
template class std::_Tmap_traits<RBX::Instance *,RBX::HistoryItem,std::less<RBX::Instance *>,std::allocator<std::pair<RBX::Instance * const,RBX::HistoryItem> >,0>;
template class std::_Tmap_traits<RBX::Reflection::PropertyDescriptor const *,RBX::Reflection::Value,std::less<RBX::Reflection::PropertyDescriptor const *>,std::allocator<std::pair<RBX::Reflection::PropertyDescriptor const * const,RBX::Reflection::Value> >,0>;
template class std::_Tree<std::_Tmap_traits<RBX::Instance *,RBX::HistoryItem,std::less<RBX::Instance *>,std::allocator<std::pair<RBX::Instance * const,RBX::HistoryItem> >,0> >;
template class std::_Tree<std::_Tmap_traits<RBX::Reflection::PropertyDescriptor const *,RBX::Reflection::Value,std::less<RBX::Reflection::PropertyDescriptor const *>,std::allocator<std::pair<RBX::Reflection::PropertyDescriptor const * const,RBX::Reflection::Value> >,0> >;
template class std::allocator<RBX::HistoryRecord *>;
template class std::allocator<std::_List_nod<RBX::HistoryRecord *,std::allocator<RBX::HistoryRecord *> >::_Node *>;
template class std::allocator<std::_List_nod<RBX::HistoryRecord *,std::allocator<RBX::HistoryRecord *> >::_Node>;
template class std::allocator<std::_Tree_nod<std::_Tmap_traits<RBX::Instance *,RBX::HistoryItem,std::less<RBX::Instance *>,std::allocator<std::pair<RBX::Instance * const,RBX::HistoryItem> >,0> >::_Node *>;
template class std::allocator<std::_Tree_nod<std::_Tmap_traits<RBX::Reflection::PropertyDescriptor const *,RBX::Reflection::Value,std::less<RBX::Reflection::PropertyDescriptor const *>,std::allocator<std::pair<RBX::Reflection::PropertyDescriptor const * const,RBX::Reflection::Value> >,0> >::_Node *>;
template class std::list<RBX::HistoryRecord *,std::allocator<RBX::HistoryRecord *> >;
template class std::map<RBX::Instance *,RBX::HistoryItem,std::less<RBX::Instance *>,std::allocator<std::pair<RBX::Instance * const,RBX::HistoryItem> > >;
template class std::map<RBX::Reflection::PropertyDescriptor const *,RBX::Reflection::Value,std::less<RBX::Reflection::PropertyDescriptor const *>,std::allocator<std::pair<RBX::Reflection::PropertyDescriptor const * const,RBX::Reflection::Value> > >;

#include "v8tree/Instance.h"

void RBX::HistoryRecord::play()
{
    for (iterator it = begin(); it != end(); ++it) it->second.play();
}

void RBX::HistoryRecord::unplay()
{
    for (iterator it = begin(); it != end(); ++it) {
        HistoryItem& item = it->second;
        switch (item.kind) {
        case 1: item.object->setParent(NULL); break;
        case 2:
            std::for_each(item.properties.begin(), item.properties.end(),
                boost::bind(&HistoryItem::unplayProperty, &item, _1));
            break;
        case 3: item.unplay(); break;
        }
    }
}

#include <stdlib.h>

// The disassembly calls this through an import slot ([0x802890]).
extern "C" __declspec(dllimport) void __cdecl _invalid_parameter_noinfo(void);

// INFERRED: checked (SECURE_SCL) tree const_iterator = { container*, node* }.
struct TreeIter {
    void* cont;
    char* ptr;
};

// INFERRED: destination output iterator passed and returned by value (two words).
struct DestIter {
    int a;
    int b;
};

extern "C" int __fastcall fn_00587710(void* self, int unusedEdx, int a1, int a2, int a3, int a4);
// INFERRED: _Tree::const_iterator::_Inc, __thiscall on the iterator
extern "C" void __fastcall fn_005b7250(void* self, int unusedEdx);

// INFERRED: checked std::copy / _Copy_opt over a map<InstanceHandle,int> range
// into an insert-style output iterator; returns the output pointer in eax.
extern "C" DestIter* fn_00588240(DestIter* out, TreeIter first, TreeIter last, DestIter dest)
{
    TreeIter it = first;
    for (;;) {
        if (!it.cont || it.cont != last.cont)
            _invalid_parameter_noinfo();
        if (it.ptr == last.ptr)
            break;
        if (!it.cont)
            _invalid_parameter_noinfo();
        char* head = *(char**)it.cont;
        if (it.ptr == *(char**)(head + 0x18))
            _invalid_parameter_noinfo();

        void* valp = it.ptr + 0xc;
        fn_00587710(&dest.b, 0, 0, (int)&dest.a, (int)&valp, 0);
        fn_005b7250(&it, 0);
    }
    out->a = dest.a;
    out->b = dest.b;
    return out;
}
