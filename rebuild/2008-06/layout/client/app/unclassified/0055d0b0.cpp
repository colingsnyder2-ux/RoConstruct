// =============================================================================
// 0055d0b0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/0055d0b0.cpp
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

// from server: 100% by king_originala
struct S
{
	char storage[28];

	S(const S &);
	~S();
};

typedef S *(__thiscall *CopyFunction)(S *, const S &);
typedef void (__thiscall *DestroyFunction)(S *);
typedef S (__cdecl *ConcatFunction)(const S &, const char *);

extern CopyFunction copyFunction;
extern DestroyFunction destroyFunction;
extern ConcatFunction concatenate;
extern S __cdecl construct();

__forceinline S::S(const S &other)
{
	copyFunction(this, other);
}

__forceinline S::~S()
{
	destroyFunction(this);
}

S __cdecl sub_55D0B0(const char *text)
{
	return static_cast<const S &>(concatenate(construct(), text));
}
