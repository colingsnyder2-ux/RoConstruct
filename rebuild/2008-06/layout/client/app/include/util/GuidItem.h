// GuidItem.h
// Declares __declspec.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)

#pragma once
#include "util/Guid.h"

namespace RBX {
namespace Network { class Replicator; }
// Original Instance RTTI has GuidItem<Instance> as its primary base.
// Virtual slot follows roc_instance_guid_callback_5e8a3f385d045a38.cpp; the active donor
// Instance stores Guid elsewhere and must not use this candidate yet.
template<class T>
class __declspec(novtable) GuidItem {
    friend class Network::Replicator;
public:
    GuidItem() : registeredGuid(false) {}
    ~GuidItem();
    void registerGuid();
    void unregisterGuid();
    // INFERRED: Replicator item writers 004b47b0/004b8620/004b6d10 call registerGuid (0049bba0) then read the guid inline (`lea ecx,[instance+8]`)
    const Guid& getGuid() const { const_cast<GuidItem*>(this)->registerGuid(); return guid; }
protected:
    virtual void onGuidChanged() {}
    bool registeredGuid;
    Guid guid;
	public:
		// INFERRED: 0049ba80 (cdecl): true with NULL for the null scope Name, else locks the registry mutex (singleton 009705e8 +0x20) and finds the Guid::Data.
		static bool sub_0049ba80(const RBX::Guid::Data& id, T*& item);
		static bool lookupByGuid(const RBX::Guid::Data& id, T*& item); // 0049ba80
		void sub_004b3dd0(const RBX::Guid::Data& data);   // INFERRED: 004b3dd0, placeholder name (identity tier), body byte-proved (Inferred_004b3dd0.cpp)
		void setGuid(const RBX::Guid::Data& data); // 004b3dd0
};
}

