// =============================================================================
// Target_apply.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/tool/Target_apply.cpp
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

extern "C" long __cdecl _InterlockedExchangeAdd(volatile long*, long);
extern "C" long __cdecl _InterlockedIncrement(volatile long*);
extern "C" long __cdecl _InterlockedDecrement(volatile long*);

struct String {
	char data[28];
};

extern const char* (__thiscall *string_c_str)(const String*);

struct RefCount {
	virtual void unused();
	virtual void dispose();
	virtual void destroy();
	volatile long strong;
	volatile long weak;
};

struct Holder {
	RefCount* ptr;
	Holder& __thiscall assign(const Holder&);
	~Holder();
};

Holder::~Holder()
{
	if (ptr) {
		RefCount* p = ptr;
		if (_InterlockedDecrement(&p->strong) == 0) {
			p->dispose();
			if (_InterlockedDecrement(&p->weak) == 0)
				p->destroy();
		}
	}
}

struct Document {
	char padding[0x110];
	String name;
};

struct S;
typedef void (__thiscall *NameFunction)(S*, const char*);

struct Table {
	char padding[0x58];
	NameFunction setName;
};

struct S {
	Table* table;
	char padding[0x50];
	Document* document;
	Holder holder;

	void __thiscall update(int, int, int);
	void __thiscall f(Document* volatile, Holder);
};

void S::f(Document* volatile value, Holder reference)
{
	document = value;
	holder.assign(reference);
	NameFunction* slot = &table->setName;
	const char* name = string_c_str(&value->name);
	(*slot)(this, name);
	update(0, 1, 0);
}
