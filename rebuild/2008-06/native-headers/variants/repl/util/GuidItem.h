#pragma once
#include "util/Guid.h"

namespace RBX {
// Original Instance RTTI has GuidItem<Instance> as its primary base.
// Virtual slot follows roc_instance_guid_callback_5e8a3f385d045a38.cpp; the active donor
// Instance stores Guid elsewhere and must not use this candidate yet.
template<class T>
class __declspec(novtable) GuidItem {
public:
    GuidItem() : registeredGuid(false) {}
    ~GuidItem();
    void registerGuid();
    // INFERRED: Replicator item writers 004b47b0/004b8620/004b6d10 read the guid inline (`lea ecx,[instance+8]`)
    const Guid& getGuid() const { return guid; }
public:
    // scratch: public (readInstanceNew 004b7250 calls onGuidChanged slot 0 and unregisterGuid 004b3760 on the new instance)
    void unregisterGuid();
    virtual void onGuidChanged() {}
public:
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

