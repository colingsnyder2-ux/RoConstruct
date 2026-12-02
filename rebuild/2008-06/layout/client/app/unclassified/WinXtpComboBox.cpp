// =============================================================================
// WinXtpComboBox.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/WinXtpComboBox.cpp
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

// native-profile: vendor
// Target 006a8000: ?OnRemoved@CXTPControlComboBox@@MAEXXZ = ShowHideEditControl(); CXTPControlPopup::OnRemoved();
// (006a7f90 is ShowHideEditControl, 006aaf80 the popup base). Verbatim upstream Xtreme Toolkit Pro 11.2.2 translation unit:
// tools/libs/xtp-11.2.2/Source/CommandBars/XTPControlComboBox.cpp, same prelude as Exact_XTPSystemHelpers.cpp.
// native-flags: /O2 /Ob1 /GS- /EHsc /MD /D_AFXDLL /D_DLL /D_LIB /D_XTP_STATICLINK /I{headers}/../../../work/native-client/xtp-shadow /I{headers}/../../../tools/libs/xtp-11.2.2/Source /FICommon/XTPDLLExports.h /FIXTToolkitPro.h /I{headers}/../../../tools/libs/xtp-11.2.2/Source/Common
#include "CommandBars/XTPControlComboBox.cpp"
