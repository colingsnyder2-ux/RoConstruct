// =============================================================================
// CXTPReportRecordItem.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/CXTPReportRecordItem.cpp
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

#include "../../../../native-classes/XTPReportRecordItem.cpp"
// INFERRED: 006c7dd0 is a 5-byte jump to CArray<class CXTPReportInplaceButton *,class CXTPReportInplaceButton *>::~CArray<class CXTPReportInplaceButton *,class CXTPReportInplaceButton *>: the destructor of a derived class with nothing of its own to destroy; the class name is a placeholder.
struct __declspec(novtable) Thunk_006c7dd0 : CArray<class CXTPReportInplaceButton *,class CXTPReportInplaceButton *> { ~Thunk_006c7dd0(); };
Thunk_006c7dd0::~Thunk_006c7dd0() {}
