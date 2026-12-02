// =============================================================================
// ChangeHistoryService.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/ChangeHistoryService.cpp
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

void RBX::ChangeHistoryService::initializeBase()
{
    if (enabled) {
        commit("base");
        while (history.size() > 1)
            mergeFirst();
    }
}

#include "security/SecurityContext.h"

void RBX::ChangeHistoryService::setEnabled(bool value)
{
    Security::Context::current().requirePermission(Security::Administrator, "ChangeHistoryService.enabled");
    if (value != enabled) {
        enabled = value;
        if (value) start();
        else {
            reset();
            connectionAdded.disconnect();
            connectionRemoved.disconnect();
            connectionChanged.disconnect();
        }
    }
}

void RBX::ChangeHistoryService::onServiceProvider(const ServiceProvider* oldProvider, const ServiceProvider* newProvider)
{
    if (oldProvider) {
        reset();
        connectionAdded.disconnect();
        connectionRemoved.disconnect();
        connectionChanged.disconnect();
        context = NULL;
    }
    if (newProvider) context = const_cast<ServiceProvider*>(newProvider);
}

#include "v8datamodel/HistoryRecord.h"

void RBX::ChangeHistoryService::onHistoryAdded(boost::shared_ptr<Instance> instance)
{
    if (playing) return;
    if (instance.get() == this) return;
    if (dynamic_cast<Service*>(instance.get())) return;
    if (current) current->get(instance)->captureAll();
}

void RBX::ChangeHistoryService::onHistoryRemoving(boost::shared_ptr<Instance> instance)
{
    if (playing) return;
    if (instance.get() == this) return;
    if (dynamic_cast<Service*>(instance.get())) return;
    if (current) current->get(instance)->reset();
}

void RBX::ChangeHistoryService::onHistoryChanged(boost::shared_ptr<Instance> instance,
    const Reflection::PropertyDescriptor* property)
{
    if (!playing && instance.get() != this && current) current->get(instance)->update(property);
}

bool RBX::ChangeHistoryService::queryPlay(std::string& result, int count)
{
    if (!enabled) return false;
    std::list<HistoryRecord*>::iterator it = forward;
    for (int i = 0; i < count; ++i) {
        if (it == history.end()) return false;
        ++it;
    }
    if (it == history.end()) return false;
    result = (*it)->name;
    return true;
}

bool RBX::ChangeHistoryService::queryUnplay(std::string& result, int count)
{
    if (!enabled) return false;
    std::list<HistoryRecord*>::iterator it = backward;
    for (int i = 0; i < count; ++i) {
        if (it == history.begin()) return false;
        --it;
    }
    if (it == history.end()) return false;
    if (it == history.begin()) return false;
    result = (*it)->name;
    return true;
}

// RBX::ChangeHistoryService::getCanUndo / getCanRedo (00589d60 / 00589ed0)
// INFERRED: names from BoundFuncDesc N=0 registrations at 007f40b0 ("GetCanUndo",
// 007f40ba) and 007f40e0 ("GetCanRedo", 007f40ea) into BoundFuncDesc<ChangeHistoryService,
// RBX::Reflection::Tuple(void), 0>; result Tuple (RTTI .?AUTuple@Reflection@RBX@@).
// Body mirrors src/2008-06/00589d60.cpp / 00589ed0.cpp (mined analog, statement order)
// with the real RBX types. Value::set(text) reproduces the inlined
// Value::operator=(std::string) body of the original (any::swap + holder destroy).
#include "reflection/reflection.h"
#include "reflection/type.h"
#include <string>

RBX::Reflection::Tuple RBX::ChangeHistoryService::getCanUndo()
{
    std::string text;
    if (enabled && queryUnplay(text, 0)) {
        RBX::Reflection::Tuple values(2);
        bool flag = true;
        values.values[0] = flag;
        values.values[1].set(text);
        return values;
    } else {
        RBX::Reflection::Tuple values(1);
        bool flag = false;
        values.values[0] = flag;
        return values;
    }
}

RBX::Reflection::Tuple RBX::ChangeHistoryService::getCanRedo()
{
    std::string text;
    if (enabled && queryPlay(text, 0)) {
        RBX::Reflection::Tuple values(2);
        bool flag = true;
        values.values[0] = flag;
        values.values[1].set(text);
        return values;
    } else {
        RBX::Reflection::Tuple values(1);
        bool flag = false;
        values.values[0] = flag;
        return values;
    }
}

// Reflection registrations of the two bodies above (dynamic initializers 007f40b0 / 007f40e0: security 1, name
// strings 008319a0 "GetCanUndo" / 008319ac "GetCanRedo", BoundFuncDesc<ChangeHistoryService, Tuple(), 0> ctor 0058b0f0,
// objects 00975a88 / 00975b08). They follow the four ChangeHistoryService registrations of
// InitStatics_ChangeHistoryService.cpp (007f3ff0..007f4080) in the original initializer order.
// INFERRED: object names (not in the binary).
namespace RBX {
	static Reflection::BoundFuncDesc<ChangeHistoryService, Reflection::Tuple(), 0> desc_GetCanUndo(&ChangeHistoryService::getCanUndo, "GetCanUndo", Reflection::FunctionDescriptor::AnyCaller);   // 00975a88 (007f40b0)
	static Reflection::BoundFuncDesc<ChangeHistoryService, Reflection::Tuple(), 0> desc_GetCanRedo(&ChangeHistoryService::getCanRedo, "GetCanRedo", Reflection::FunctionDescriptor::AnyCaller);   // 00975b08 (007f40e0)
}

// INFERRED: RBX::ChangeHistoryService::sub_0058c540 (placeholder name for 0058c540 from the identity tier; body byte-proved against the native headers by the placeholder lane)

void RBX::ChangeHistoryService::sub_0058c540(std::string name)
{
	commit(name.c_str());
}
