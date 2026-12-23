// =============================================================================
// scopedassign.h
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/include/util/scopedassign.h
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#ifndef UTIL_SCOPEDASSIGN_H
#define UTIL_SCOPEDASSIGN_H

namespace RBX
{

// SIZE 0x8
template <class T>
class ScopedAssign
{
public:
	ScopedAssign(T& value, const T& newValue) : value(&value), oldValue(value) { value = newValue; }

	~ScopedAssign() { *value = oldValue; }

private:
	T* value;   // 0x00
	T oldValue; // 0x04
};

// clang-format off
// TEMPLATE: WEBSERVICE 0x1019bf50
// RBX::ScopedAssign<int>::~ScopedAssign<int>
// clang-format on

} // namespace RBX

#endif // UTIL_SCOPEDASSIGN_H
