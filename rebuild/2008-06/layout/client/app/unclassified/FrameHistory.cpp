// =============================================================================
// FrameHistory.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/FrameHistory.cpp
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

// native-flags: /O2 /Ob2 /Oi /Ot /Oy /GF /GS- /EHsc /MD /fp:fast /I{headers}/../../../tools/libs/ogre-1.4.5/ogrenew/OgreMain/include
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast
#include <windows.h>
#include <ddraw.h>
#include <vector>
#include <algorithm>
#include <OgreRoot.h>
#include <OgreResourceManager.h>
#include <OgreResourceGroupManager.h>
#include <OgreStringConverter.h>
#include <OgreString.h>
#include <OgreLogManager.h>
#include "OgreRbx/VisualEngine2008.h"
#include <OgreSceneManager.h>
#include <OgreRenderTarget.h>
#include <OgreMaterialManager.h>
#include <OgreTextureManager.h>
#include <OgreMeshManager.h>
#include <OgreMesh.h>
#include <OgreSubMesh.h>
#include "OgreRbxNode/RbxSceneNode2008.h"
#include "OgreRbxNode/TwoDManager2008.h"
#include "OgreRbx/RbxSceneManager2008.h"
#include <OgreRenderWindow.h>
#include <OgreViewport.h>
#include <OgreCamera.h>
#include <OgreConfigOptionMap.h>
#include <OgreRenderSystem.h>
#include <d3d9.h>
#include <stdexcept>
#include <stdio.h>

template void std::sort<float*>(float*, float*);

namespace Ogre
{
// 006785b0 (VisualEngine constructor 006786dd)
FrameHistory::FrameHistory()
	: count(0)
{
}

// 0071f210 (ICF-folded getter, INFERRED name): returns the frame count at +0x0; RbxEntity 0067daf0 calls it.
int FrameHistory::getCount() const
{
	return count;
}

// 006785f0 (RbxEntity 0067e26a)
void FrameHistory::push(const Frame& frame)
{
	frames[count % 100] = frame;
	++count;
}

// 00678630 (CRobloxView 0045e00d / 0045e302 / 0045e590, RbxEntity 0067de7d / 0067e277 / 0067ee23)
FrameHistory::Frame* FrameHistory::get(int ago)
{
	int index = count - ago - 1;
	return &frames[index % 100];
}

// 00679990 (RbxEntity 0067de8c)
float FrameHistory::median(int n)
{
	if (n > 99 || count < n)
		return -1.0f;
	std::vector<float> values(n);
	values.clear();
	for (int i = 1; i <= n; ++i)
		values.push_back(frames[(count - i) % 100].time);
	std::sort(values.begin(), values.end());
	return values[n / 2];
}

}
