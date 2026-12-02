// =============================================================================
// V8treeMiscO.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8tree/V8treeMiscO.cpp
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

// 2008-06 BoundFuncDesc<_, _, 2> constructors at 00559cb0 (RBX::Instance) and 00579360 (RBX::DataModel).
// C2995 showed reflection/reflection.h already defines the constructor body, so this file must not redefine it.
// The constructors are emitted by explicitly instantiating the two descriptor classes.
#include "reflection/reflection.h"
#include "v8tree/Instance.h"
#include "v8datamodel/DataModel.h"
#include <boost/shared_ptr.hpp>
#include <string>

namespace RBX
{
	namespace Reflection
	{
		template class BoundFuncDesc<RBX::Instance, boost::shared_ptr<RBX::Instance>(std::string, bool), 2>;
		template class BoundFuncDesc<RBX::DataModel, std::string(std::string, bool), 2>;
		// 00579990 execute (vtable 0083008c slot 1, RTTI .?AV?$BoundFuncDesc@VDataModel@RBX@@$$A6AXXZ$0A@@Reflection@RBX@@):
		// dynamic_cast<DataModel*> (type descriptor 0092e8a0) then the bound void() member call through +0x38/+0x3c.
		template class BoundFuncDesc<RBX::DataModel, void(), 0>;
	}
}

// INFERRED: fn_006a0920 is operator new(size_t); the disassembly pushes only the size.
// INFERRED: fn_0062a360 is the out-of-line holder(const ValueType&) constructor (thiscall).
// The constructor is declared as a real thiscall member and aliased to fn_0062a360 at link
// time so no edx dummy load is emitted (original only sets ecx).
#include <new>

extern "C" void* fn_006a0920(unsigned size);
extern "C" int __fastcall fn_0062a360(void* self, int unusedEdx, int a1);

struct FuncHolder
{
    // INFERRED: opaque layout; vptr at 0, boost::function (0x20 bytes) at 8, total 0x28
    char raw[0x28];

    static void* operator new(unsigned size) { return fn_006a0920(size); }
    static void operator delete(void* p) { ::operator delete(p); }

    FuncHolder(const void* value); // INFERRED: == fn_0062a360 (thiscall, 1 stack arg)
};

#pragma comment(linker, "/alternatename:??0FuncHolder@@QAE@PBX@Z=@fn_0062a360@12")

extern "C" FuncHolder* __fastcall fn_0062a3d0(FuncHolder* self, int unusedEdx)
{
    return new FuncHolder(self->raw + 8);
}
