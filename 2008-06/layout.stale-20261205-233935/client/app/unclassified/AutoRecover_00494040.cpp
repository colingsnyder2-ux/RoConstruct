// =============================================================================
// AutoRecover_00494040.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00494040.cpp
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

// INFERRED: no class header was provided. Instead of hand-writing the thunk, I model the
// layout that makes the compiler emit it: Player has a primary base of 0x14 bytes
// (vptr + 16 bytes) and a second polymorphic base at offset 0x14 with a virtual destructor.
// Player's destructor overrides the second base's, so the compiler generates the
// `vector deleting destructor'`adjustor{20}' thunk (sub ecx,0x14 ; jmp primary) in the vtable.
namespace RBX
{
namespace Network
{

// INFERRED: placeholder for whatever the real first base is; 4-byte vptr + 16 bytes = 0x14
struct PlayerBase0 {
    virtual ~PlayerBase0();
    char pad[16];
};

// INFERRED: placeholder for the real second base (at offset 0x14) with a virtual destructor
struct PlayerBase1 {
    virtual ~PlayerBase1();
};

class Player : public PlayerBase0, public PlayerBase1 {
public:
    Player();
    virtual ~Player();
};

// Defining the constructor forces the vtable (and its adjustor thunks) to be emitted here.
Player::Player()
{
}

} // namespace Network
} // namespace RBX
