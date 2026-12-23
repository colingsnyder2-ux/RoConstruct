// =============================================================================
// BoostFunction_manage.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/BoostFunction_manage.cpp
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

// INFERRED: the owner is a Guid::Data-like pair at this+8 of the BoundFuncDesc; only the two stores are observable.
struct Key {
	unsigned int first;
	unsigned int second;
	void Set(int, int);
};
void Key::Set(int a, int b)
{
	first = a;
	second = b;
}

// INFERRED names noArguments/noResults from the existing 005b03b0 unit; bodies are exactly the original bytes' behavior.
unsigned int noArguments() { return 0; }
void noResults() {}

struct Table {
	void (__cdecl* manage)(const void*, void*, int);
};
struct Function {
	Table* table;
	unsigned char padding[4];
	unsigned char data[24];
	Function(const Function&);
	~Function();
};
inline Function::Function(const Function& other) : table(0)
{
	if (other.table) {
		table = other.table;
		other.table->manage(other.data, data, 0);
	}
}
inline Function::~Function()
{
	if (table) {
		void (__cdecl* manage)(const void*, void*, int) = table->manage;
		if (manage)
			manage(data, data, 1);
	}
}
struct Base {
	Table* table;
	unsigned char padding[4];
	unsigned char data[24];
	Base(void*, void*, Function);
};
Base::Base(void*, void*, Function function) : table(0)
{
	if (function.table) {
		table = function.table;
		function.table->manage(function.data, data, 0);
	}
}
