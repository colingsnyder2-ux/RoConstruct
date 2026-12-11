// =============================================================================
// Unit_00439ba0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/Unit_00439ba0.cpp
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

#pragma include_alias(<afxwin.h>, <roc_espeon_mfcnativeheader280d8d01456bb571.cpp>)
#pragma include_alias("afxwin.h", "roc_espeon_mfcnativeheader280d8d01456bb571.cpp")
#pragma include_alias(<afx.h>, <roc_espeon_mfcnativeheaderf430fdc1f4655d18.cpp>)
#pragma include_alias("afx.h", "roc_espeon_mfcnativeheaderf430fdc1f4655d18.cpp")
#pragma include_alias(<afxver_.h>, <roc_espeon_mfcnativeheader88c03f249389dac1.cpp>)
#pragma include_alias("afxver_.h", "roc_espeon_mfcnativeheader88c03f249389dac1.cpp")
#pragma include_alias(<afxv_w32.h>, <roc_espeon_mfcnativeheader46f3ea44f9168d89.cpp>)
#pragma include_alias("afxv_w32.h", "roc_espeon_mfcnativeheader46f3ea44f9168d89.cpp")
#pragma include_alias(<afxv_dll.h>, <roc_espeon_mfcnativeheader2f795edbf7702b59.cpp>)
#pragma include_alias("afxv_dll.h", "roc_espeon_mfcnativeheader2f795edbf7702b59.cpp")
#pragma include_alias(<mfcassem.h>, <roc_espeon_mfcnativeheaderf10ba24e78aa8f94.cpp>)
#pragma include_alias("mfcassem.h", "roc_espeon_mfcnativeheaderf10ba24e78aa8f94.cpp")
#pragma include_alias(<afxstr.h>, <roc_espeon_mfcnativeheaderd098d85d4c8b2c2d.cpp>)
#pragma include_alias("afxstr.h", "roc_espeon_mfcnativeheaderd098d85d4c8b2c2d.cpp")
#pragma include_alias(<atlcore.h>, <roc_espeon_mfcnativeheader9fb5b03d046fee95.cpp>)
#pragma include_alias("atlcore.h", "roc_espeon_mfcnativeheader9fb5b03d046fee95.cpp")
#pragma include_alias(<atldef.h>, <roc_espeon_mfcnativeheadera08092bcf50e88d6.cpp>)
#pragma include_alias("atldef.h", "roc_espeon_mfcnativeheadera08092bcf50e88d6.cpp")
#pragma include_alias(<atlrc.h>, <roc_espeon_mfcnativeheadera42dcb38b6b51843.cpp>)
#pragma include_alias("atlrc.h", "roc_espeon_mfcnativeheadera42dcb38b6b51843.cpp")
#pragma include_alias(<atlchecked.h>, <roc_espeon_mfcnativeheaderdbfafe36d028a07b.cpp>)
#pragma include_alias("atlchecked.h", "roc_espeon_mfcnativeheaderdbfafe36d028a07b.cpp")
#pragma include_alias(<atlexcept.h>, <roc_espeon_mfcnativeheader947daedc1cd6318a.cpp>)
#pragma include_alias("atlexcept.h", "roc_espeon_mfcnativeheader947daedc1cd6318a.cpp")
#pragma include_alias(<atltrace.h>, <roc_espeon_mfcnativeheaderbda27626c7bbc1b4.cpp>)
#pragma include_alias("atltrace.h", "roc_espeon_mfcnativeheaderbda27626c7bbc1b4.cpp")
#pragma include_alias(<atlconv.h>, <roc_espeon_mfcnativeheaderbc0af37bb4222087.cpp>)
#pragma include_alias("atlconv.h", "roc_espeon_mfcnativeheaderbc0af37bb4222087.cpp")
#pragma include_alias(<atlalloc.h>, <roc_espeon_mfcnativeheaderf3175658669c56f0.cpp>)
#pragma include_alias("atlalloc.h", "roc_espeon_mfcnativeheaderf3175658669c56f0.cpp")
#pragma include_alias(<atlsimpcoll.h>, <roc_espeon_mfcnativeheader6640c5c238e46169.cpp>)
#pragma include_alias("atlsimpcoll.h", "roc_espeon_mfcnativeheader6640c5c238e46169.cpp")
#pragma include_alias(<cstringt.h>, <roc_espeon_mfcnativeheader5de12a84109ce944.cpp>)
#pragma include_alias("cstringt.h", "roc_espeon_mfcnativeheader5de12a84109ce944.cpp")
#pragma include_alias(<atlsimpstr.h>, <roc_espeon_mfcstringcallsa7016f3a175a8c2b.cpp>)
#pragma include_alias("atlsimpstr.h", "roc_espeon_mfcstringcallsa7016f3a175a8c2b.cpp")
#pragma include_alias(<atlmem.h>, <roc_espeon_mfcnativeheadere714cdcba4a1907e.cpp>)
#pragma include_alias("atlmem.h", "roc_espeon_mfcnativeheadere714cdcba4a1907e.cpp")
#pragma include_alias(<atlcommem.h>, <roc_espeon_mfcnativeheader78614a5d9b4ba718.cpp>)
#pragma include_alias("atlcommem.h", "roc_espeon_mfcnativeheader78614a5d9b4ba718.cpp")
#pragma include_alias(<atlcomcli.h>, <roc_espeon_mfcnativeheader49eb5239674d4c30.cpp>)
#pragma include_alias("atlcomcli.h", "roc_espeon_mfcnativeheader49eb5239674d4c30.cpp")
#pragma include_alias(<cstringt.inl>, <roc_espeon_mfcnativeheader8d9851f9814f5387.cpp>)
#pragma include_alias("cstringt.inl", "roc_espeon_mfcnativeheader8d9851f9814f5387.cpp")
#pragma include_alias(<atltime.h>, <roc_espeon_mfcnativeheader5c30e069f5c89414.cpp>)
#pragma include_alias("atltime.h", "roc_espeon_mfcnativeheader5c30e069f5c89414.cpp")
#pragma include_alias(<atltime.inl>, <roc_espeon_mfcnativeheaderf65a0552d9e46d8a.cpp>)
#pragma include_alias("atltime.inl", "roc_espeon_mfcnativeheaderf65a0552d9e46d8a.cpp")
#pragma include_alias(<afxcoll.h>, <roc_espeon_mfcnativeheadere609fa036c4edafa.cpp>)
#pragma include_alias("afxcoll.h", "roc_espeon_mfcnativeheadere609fa036c4edafa.cpp")
#pragma include_alias(<afxstat_.h>, <roc_espeon_mfcnativeheader2868ab515b93fc8c.cpp>)
#pragma include_alias("afxstat_.h", "roc_espeon_mfcnativeheader2868ab515b93fc8c.cpp")
#pragma include_alias(<atltypes.h>, <roc_espeon_mfcnativeheader3416078e90aad117.cpp>)
#pragma include_alias("atltypes.h", "roc_espeon_mfcnativeheader3416078e90aad117.cpp")
#pragma include_alias(<atltypes.inl>, <roc_espeon_mfcnativeheader656810e957b5a6aa.cpp>)
#pragma include_alias("atltypes.inl", "roc_espeon_mfcnativeheader656810e957b5a6aa.cpp")
#pragma include_alias(<afxtls_.h>, <roc_espeon_mfcnativeheader5b29982cec2c5a31.cpp>)
#pragma include_alias("afxtls_.h", "roc_espeon_mfcnativeheader5b29982cec2c5a31.cpp")
#pragma include_alias(<afxcoll.inl>, <roc_espeon_mfcnativeheadere4694c4e7dceee5b.cpp>)
#pragma include_alias("afxcoll.inl", "roc_espeon_mfcnativeheadere4694c4e7dceee5b.cpp")
#pragma include_alias(<afx.inl>, <roc_espeon_mfcnativeheader62a88db7d8698e91.cpp>)
#pragma include_alias("afx.inl", "roc_espeon_mfcnativeheader62a88db7d8698e91.cpp")
#pragma include_alias(<afxres.h>, <roc_espeon_mfcnativeheadereab43ff852a77c61.cpp>)
#pragma include_alias("afxres.h", "roc_espeon_mfcnativeheadereab43ff852a77c61.cpp")
#pragma include_alias(<afxcomctl32.h>, <roc_espeon_mfcnativeheadere96c3697e9ff2169.cpp>)
#pragma include_alias("afxcomctl32.h", "roc_espeon_mfcnativeheadere96c3697e9ff2169.cpp")
#pragma include_alias(<afxmsg_.h>, <roc_espeon_mfcnativeheader9062d77c1f27f861.cpp>)
#pragma include_alias("afxmsg_.h", "roc_espeon_mfcnativeheader9062d77c1f27f861.cpp")
#pragma include_alias(<afxdd_.h>, <roc_espeon_mfcnativeheader93eaeb27d5d71f5f.cpp>)
#pragma include_alias("afxdd_.h", "roc_espeon_mfcnativeheader93eaeb27d5d71f5f.cpp")
#pragma include_alias(<afxdll_.h>, <roc_espeon_mfcnativeheader9a76b412854b2e98.cpp>)
#pragma include_alias("afxdll_.h", "roc_espeon_mfcnativeheader9a76b412854b2e98.cpp")
#pragma include_alias(<afxcomctl32.inl>, <roc_espeon_mfcnativeheader0881c31addcca98d.cpp>)
#pragma include_alias("afxcomctl32.inl", "roc_espeon_mfcnativeheader0881c31addcca98d.cpp")
#pragma include_alias(<afxwin1.inl>, <roc_espeon_mfcnativeheader49a53b5325f634fe.cpp>)
#pragma include_alias("afxwin1.inl", "roc_espeon_mfcnativeheader49a53b5325f634fe.cpp")
#pragma include_alias(<afxwin2.inl>, <roc_espeon_mfcnativeheaderca2d9dc95a113b42.cpp>)
#pragma include_alias("afxwin2.inl", "roc_espeon_mfcnativeheaderca2d9dc95a113b42.cpp")
#pragma include_alias(<afxwin3.inl>, <roc_espeon_mfcnativeheader60402c5e89630019.cpp>)
#pragma include_alias("afxwin3.inl", "roc_espeon_mfcnativeheader60402c5e89630019.cpp")
#pragma include_alias(<afxwin4.inl>, <roc_espeon_mfcnativeheader6353026942e4251d.cpp>)
#pragma include_alias("afxwin4.inl", "roc_espeon_mfcnativeheader6353026942e4251d.cpp")

#define _CPPUNWIND 1
#define _AFXDLL 1
#include <afxwin.h>

//

//

typedef CString String;
struct Descriptor {
    char pad[8];
    void* key;
};

struct Item {
    char pad[0x10c];
    char handle[0x20];
    Descriptor* descriptor;
    String copy();
};

// claudeA 2026-10-26: Arr/Items/Group model XTP's inline GetChilds()->GetCount() (CArray::GetSize, m_nSize at
// items+0x28) chain; the nested inline accessors give the target's loop-exit reload order (selected, item, this).
struct Arr {
    char pad[8];
    int size;
    int GetSize() const { return size; }
};
struct Items {
    char pad[0x20];
    Arr arr;
    long GetCount() const { return (long)arr.GetSize(); }
    Item* at(int) const;
};

struct Group {
    char pad[0xc0];
    Items* items;
    Group* insert(int, Item*);
    Items* GetChilds() const { return items; }
};

struct Listener {
    char pad[0x18];
    void notify(void* const&);
};

// Map::find stands in for std::map<K*,T*>::operator[] (0x5644a0). It must be a visible callee that the
// compiler sees as not capturing the key's address (a leaf body here): only then may the push_back temp
// reuse the dead `item` slot as in the target. An opaque or real std::map body leaves it in `selected`'s slot.
struct Map {
    __declspec(noinline) void*& find(void* const& key) { static void* slot; slot = key; return slot; }
};

struct Selection {
    char pad[0x19c];
    Listener listener;
    Map map;
    Group* group(void*);
    void f(Item*);
};

void Selection::f(Item* item)
{
    Group* selected = group(item->descriptor->key);
    int index = 0;
    for (; index < selected->GetChilds()->GetCount(); ++index) {
        Item* other = selected->GetChilds()->at(index);
        if (item->copy().Compare((const char*)other->copy()) < 0)
            break;
    }

    selected->insert(index, item);

    char* h = item->handle;
    map.find(item->descriptor) = h;
    listener.notify(h);
}
