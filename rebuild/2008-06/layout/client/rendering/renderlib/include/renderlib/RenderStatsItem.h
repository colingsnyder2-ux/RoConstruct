// RenderStatsItem.h
// Declares CRobloxWnd.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#ifdef NATIVE_RENDERSTATSITEM_PENDING
#include "CRobloxView.h" // first: MFC must precede <windows.h>
#endif
#include "v8datamodel/Stats.h"
#include "RenderLib/RenderStats.h"

#ifdef NATIVE_RENDERSTATSITEM_PENDING

struct NativeRenderStatsItem2008Layout;

class CRobloxWnd::RenderStatsItem : public RBX::Stats::Item
{
	friend struct ::NativeRenderStatsItem2008Layout; // tests/NativeRenderStatsItem2008Layout.cpp offset asserts

	Item* aggregation;      // +0x158 "Aggregation"
	Item* textureMemory;    // +0x15c "Memory"/"Tex"
	Item* varMemory;        // +0x160 "Memory"/"VAR"
	Item* videoMemory;      // +0x164 "Memory"/"Video"
	Item* majorChanges;     // +0x168 "State Changes"/"Major"
	Item* minorChanges;     // +0x16c "State Changes"/"Minor"
	RenderStats* renderStats; // +0x170

public:
	RenderStatsItem(RenderStats* renderStats); // 0045f340

protected:
	virtual void update(); // slot 16, 0045f570
};
#endif
