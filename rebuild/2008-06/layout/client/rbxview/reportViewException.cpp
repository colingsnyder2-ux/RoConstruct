// =============================================================================
// reportViewException.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rbxview/reportViewException.cpp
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

typedef unsigned int size_t;
void* __cdecl operator new(size_t);
void __cdecl operator delete(void*);

extern void (__thiscall* stringConstruct)(void*, const char*);
extern void (__thiscall* stringDestroy)(void*);

struct String {
	char storage[28];

	String(const char* text) { stringConstruct(this, text); }
	~String() { stringDestroy(this); }
};

struct Source {
	virtual void slot0() = 0;
	virtual const char* text() = 0;
};

struct Product {
	virtual ~Product();
	char storage[36];

	Product(const String&);
};

struct Holder {
	Product* value;

	void replace(Product* p)
	{
		Product* old = value;
		value = p;
		if (old)
			delete old;
	}
};

extern Holder current;

void __cdecl update(Source* source)
{
	current.replace(new Product(String(source->text())));
}
