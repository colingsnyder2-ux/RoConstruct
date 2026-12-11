// =============================================================================
// Accoutrement__CMainFrameConstructor.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/Accoutrement__CMainFrameConstructor.cpp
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

#include "CMainFrame.h"
#include "v8datamodel/BrickColor.h"
#include "v8datamodel/ToolsPart.h"
#include "util/FileSystem.h"
#include <atlbase.h>

extern bool nativeLockA, nativeLockB, nativeLockC;

CMainFrame::CMainFrame()
    : stateF8(false), stateF9(false), stateFA(false), monitor(NULL), resource(NULL),
      state104(false), state105(false), splitter(NULL), propertyGrid(NULL), selectionCaption(NULL)
{
    {
        DWORD value = 0;
        ATL::CRegKey key;
        if (key.Open(HKEY_CURRENT_USER, "Software\\ROBLOX Corporation\\Roblox", KEY_READ) == ERROR_SUCCESS)
            key.QueryDWORDValue("OverrideLockViewGamelayout", value);
        nativeLockA = nativeLockB = nativeLockC = (value == 1);
    }
    std::string path = RBX::FileSystem::getUserAppDataDirectory(true, NULL);
    if (path.size() > 0)
        text.Format("%s\\IDESettings.xml", path.c_str());
    RBX::FillTool::color.addListener(this);
    XTPImageManager()->InternalAddRef();
    dockingPanes.SetImageManager(XTPImageManager());
}
