// =============================================================================
// Value__StopgapValueDtor_0040a310.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/Value__StopgapValueDtor_0040a310.cpp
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

// STOPGAP 0040a310 Reflection::Value::~Value (16 B): `if (holder) delete holder` through the holder's virtual deleting destructor (slot 0). INFERRED: Value layout (holder at +4) from asm only.
namespace RBX { namespace Reflection {
struct ValueHolder { virtual ~ValueHolder(); };
class Value { void* base; ValueHolder* holder; public: ~Value(); };
Value::~Value() { delete holder; }
} }
