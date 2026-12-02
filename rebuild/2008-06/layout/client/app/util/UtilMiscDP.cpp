// =============================================================================
// UtilMiscDP.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/UtilMiscDP.cpp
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

// 006154e0: Value::genericConvert<MeshId> (inactive, draft)
#include "reflection/type.h"
#include "util/MeshId.h"
#include "util/Utilities.h"
#include "G3D/format.h"
#include "util/MeshIdType.h"
#include <stdexcept>

namespace RBX
{
	namespace Reflection
	{
		template<>
		MeshId& Value::genericConvert<MeshId>()
		{
			MeshId* id = boost::any_cast<MeshId>(&value);
			if (id)
				return *id;
			if (isType<std::string>())
			{
				MeshId v;
				if (StringConverter<MeshId>::convertToValue(*boost::any_cast<std::string>(&value), v))
				{
					value = v;
					_type = &Type::singleton<MeshId>();
					return *boost::any_cast<MeshId>(&value);
				}
			}
			throw std::runtime_error(G3D::format("Unable to cast %s to %s", _type->tag.name.c_str(), Type::singleton<MeshId>().tag.name.c_str()));
		}
	}
}

// INFERRED: no class headers were available. Everything below is reconstructed from the disassembly alone.
// INFERRED: argument types, the fn_00636a10 signature and the base constructor arguments are guesses.
// INFERRED: the original has an auto_ptr temporary with unwind (SEH) state, which is not reproduced.
#include <new>

struct PropImpl {
    void* vtbl;     // vtable g_008482f8
    void* owner;    // +4
    int   a;        // +8
    int   pad;      // +0xc (left uninitialised in the original)
    int   b;        // +0x10
    int   c;        // +0x14
};

struct BoolPropertyDescriptor {
    void*     vtbl;       // vtable g_0080bc18
    char      base[0x14]; // set up by the base constructor
    PropImpl* impl;       // +0x18
};

// INFERRED: unknown globals are the two vtables
extern "C" char g_0080bc18[];
extern "C" char g_008482f8[];

extern "C" int  __stdcall fn_00636a10(int name, int category);
extern "C" void __fastcall fn_0040a290(BoolPropertyDescriptor* self, int unusedEdx,
                                       int classDesc, int zero, int autoPtrArg);
extern "C" int  fn_006a0920(int a1);

extern "C" BoolPropertyDescriptor* __fastcall fn_006373a0(BoolPropertyDescriptor* self, int unusedEdx,
                                                           int arg1, int arg2, int arg3,
                                                           int arg4, int arg5, int arg6)
{
    int desc = fn_00636a10(arg1, arg2);
    fn_0040a290(self, 0, desc, 0, arg6);
    self->vtbl = g_0080bc18;

    PropImpl* p = (PropImpl*)fn_006a0920(0x18);
    if (p) {
        p->vtbl  = g_008482f8;
        p->owner = self;
        p->a     = arg1;
        p->b     = arg2;
        p->c     = arg3;
    }

    PropImpl* old = self->impl;
    if (p != old && old)
        ::operator delete(old);
    self->impl = p;
    return self;
}
