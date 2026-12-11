// =============================================================================
// L2_Tiny_Forwarders.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/L2_Tiny_Forwarders.cpp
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

// L2 queue: three tiny forwarders (unit-local stubs; layouts INFERRED from the asm, owner adds aliases/real headers).
namespace G3D { template<class T> struct Array; }
namespace RBX
{
struct Primitive; class Assembly; class Kernel;

struct SpatialHash { void step(const G3D::Array<Primitive*>& prims); };      // 0065abf0 (callee, defined elsewhere)
struct ContactManager {
	SpatialHash* hash;                                                       // INFERRED: [this+0] is the callee's this (mov ecx,[ecx])
	void stepWorld(const G3D::Array<Primitive*>& prims);                     // 0060cc60
};
void ContactManager::stepWorld(const G3D::Array<Primitive*>& prims) { hash->step(prims); }

struct PrimAssemblyHolder { char pad[0x24]; Assembly* assembly; };           // INFERRED: [x+0x24] read by 005e7560
struct Primitive {
	char pad[0x5c]; PrimAssemblyHolder* holder;
	Assembly* getAssemblyNoCheck() const;                                    // 005e7560
};
Assembly* Primitive::getAssemblyNoCheck() const { return holder->assembly; }

struct KernelOwner { virtual void v0(); virtual void v1(); virtual void v2(); virtual Kernel& getKernel(); }; // INFERRED: slot 3 (+0xc)
struct World {
	char pad[0x88]; KernelOwner* owner;
	Kernel& getKernel();                                                     // 005e9150
};
Kernel& World::getKernel() { return owner->getKernel(); }
}
