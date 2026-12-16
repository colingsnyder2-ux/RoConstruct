// =============================================================================
// 005964f0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/005964f0.cpp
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
struct String;

extern String* (__thiscall *copy_string)(String*, const String&);
extern void (__thiscall *destroy_string)(String*);

struct String {
	unsigned char data[28];

	String(const String& other);
	~String();
};

inline String::String(const String& other) {
	copy_string(this, other);
}

inline String::~String() {
	destroy_string(this);
}

struct Function {
	typedef void (__cdecl *Manager)(const void*, void*, int);

	struct Table {
		Manager invoke;
	};

	Table* manager;
	unsigned int reserved;
	unsigned char storage[24];

	Function(const Function& other);
	~Function();
};

inline Function::Function(const Function& other) : manager(0) {
	if (other.manager) {
		manager = other.manager;
		other.manager->invoke(other.storage, storage, 0);
	}
}

inline Function::~Function() {
	if (manager) {
		Manager invoke = manager->invoke;
		if (invoke)
			invoke(storage, storage, 1);
		manager = 0;
	}
}

struct S {
	unsigned char data[64];
	int value;

	void initialize(Function function, String text);
	S(Function function, String text, int number);
};

S::S(Function function, String text, int number) {
	initialize(function, text);
	value = number;
}
