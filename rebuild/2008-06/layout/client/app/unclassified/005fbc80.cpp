// =============================================================================
// 005fbc80.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/005fbc80.cpp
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

extern "C" void (__cdecl *invalid_parameter_noinfo)();

struct Item {
	char padding[0x148];
	void* key;
	void update(int);
};

struct Entry {
	Item* item;
	void* owner;
};

struct Items {
	char padding[0x0C];
	Entry* first;
	Entry* last;
};

struct Reference {
	void* object;
	void* owner;
	void clear();
};

struct S {
	char padding0[0x108];
	Items* items;
	char padding1[0x94];
	Reference selected;
	unsigned index;

	unsigned count();
	void f(void* key);
};

void S::f(void* key)
{
	do {
		for (unsigned i = 0; i < count(); ++i) {
			Items* list = items;
			if (i >= static_cast<unsigned>(list->last - list->first))
				invalid_parameter_noinfo();

			Item* item = list->first[i].item;
			if (item->key == key) {
				index = i;
				item->update(0);
				if (key == selected.object)
					selected.clear();
				return;
			}
		}
	} while (0);
}
