// =============================================================================
// SpCountedBase_Control.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8tree/SpCountedBase_Control.cpp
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

struct Control {
	virtual void reserved() = 0;
	virtual void dispose() = 0;
	virtual void destroy() = 0;
	volatile long strong;
	volatile long weak;
};

struct String;
extern void (__thiscall *stringConstruct)(String*, const char*);
extern void (__thiscall *stringDestroy)(String*);

struct String {
	char storage[28];
	String(const char*);
	~String();
};

inline String::String(const char* text) {
	stringConstruct(this, text);
}

inline String::~String() {
	stringDestroy(this);
}

struct S;

struct Object {
	char storage[0x178];
	void attach(S*);
};

struct Named {
	virtual void reserved() = 0;
	virtual void setName(const String&) = 0;
};

struct Result {
	Object* object;
	Control* control;
	Result(const Result&);
	~Result();
	const Result& reference() const;
};

inline const Result& Result::reference() const {
	return *this;
}

inline Result::Result(const Result& other)
	: object(other.object), control(other.control) {
	if (control)
		_InterlockedIncrement(&control->strong);
}

inline Result::~Result() {
	Control* p = control;
	if (p && _InterlockedDecrement(&p->strong) == 0) {
		p->dispose();
		if (_InterlockedDecrement(&p->weak) == 0)
			p->destroy();
	}
}

Result __cdecl createObject(unsigned int);

struct S {
	Object* f(const char*, unsigned int);
};

Object* S::f(const char* name, unsigned int kind) {
	Result result(createObject(kind).reference());
	reinterpret_cast<Named*>(result.object)->setName(String(name));
	result.object->attach(this);
	return result.object;
}
