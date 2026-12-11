// =============================================================================
// Player__X3_Unit_004995d0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/network/Player__X3_Unit_004995d0.cpp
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

struct Core {
    unsigned char data[12];
    Core(const Core&);
};

struct Argument : Core {
    bool first;
    bool second;
    ~Argument();
};

inline Argument::~Argument()
{
}

struct Result {
    unsigned char data[32];
    Result(const Result&);
    ~Result();
};

inline Result::~Result()
{
}

struct Base1 {};
struct Base2 {};

struct __multiple_inheritance S : Base1, Base2 {
    void f(Argument*);
    void consume(Result);
    void callback();
};

static unsigned char globalFlag;
extern Result __cdecl build(void (S::*)(), S*, unsigned char, Argument);

void S::f(Argument* argument)
{
    argument->first = true;
    consume(build(&S::callback, this, globalFlag, *argument));
}
