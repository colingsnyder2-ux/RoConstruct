// FrameHistoryInline.h
// Bodies of the short FrameHistory accessors, visible to every file that calls them as in the shipped client.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include "OgreRbx/VisualEngine2008.h"

namespace Ogre
{
	// Frames recorded so far.
	__declspec(noinline) inline int FrameHistory::getCount() const
	{
		return count;
	}

	__declspec(noinline) inline FrameHistory::Frame* FrameHistory::get(int ago)
	{
		int index = count - ago - 1;
		return &frames[index % 100];
	}
}
