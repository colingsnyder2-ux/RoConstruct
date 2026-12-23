// =============================================================================
// ConnectionDtor.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/ConnectionDtor.cpp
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

#include <intrin.h>
#define Connection Connection_00595370
#define SharedCount SharedCount_00595370
#define CountBase CountBase_00595370
struct CountBase {
	virtual void unused();
	virtual void dispose();
	virtual void destroy();
	long use_count;
	long weak_count;
};

struct SharedCount {
	CountBase* pi;
	~SharedCount()
	{
		CountBase* p = pi;
		if (p) {
			if (_InterlockedDecrement(&p->use_count) == 0) {
				p->dispose();
				if (_InterlockedDecrement(&p->weak_count) == 0)
					p->destroy();
			}
		}
	}
};

struct Connection {
	int reserved[2]; // INFERRED: 8 bytes before the count (offset of count is 8 in the exe)
	SharedCount count;
	bool controlling;
	void disconnect();
	~Connection();
};

Connection::~Connection()
{
	if (controlling)
		disconnect();
}
