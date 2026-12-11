// =============================================================================
// replicator__ZN_Replicator_004abaf0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/network/replicator__ZN_Replicator_004abaf0.cpp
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

#define ZNUNIT_004abaf0 1
struct Name {
    const char* text() const;
};

struct LogHandle {
    void* data[2];
    void* f();
    ~LogHandle();
};

extern LogHandle __cdecl getLog();
extern void __cdecl writeLog(void*, int, const char*, ...);
extern const Name& __cdecl getLocalScope();

struct Link {
    int value;
    int next;
};

#pragma optimize("", off)

void __cdecl report(const Name* first, const Name* second,
                    int number, const Name* last)
{
    writeLog(getLog().f(), 1,
             "Replicator: Last item %d, Last name %s",
             number, last ? last->text() : "NULL");

    writeLog(getLog().f(), 3,
             "Replicator: Can't find object for %s:%d",
             first->text(), second);

    const Name* scope = second;
    int local = first == &getLocalScope();

    do {
        Link* link = 0;
        link->value = link->next;
    } while (false);
}

#pragma optimize("", on)
