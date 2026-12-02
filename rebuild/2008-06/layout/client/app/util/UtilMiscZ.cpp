// =============================================================================
// UtilMiscZ.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/UtilMiscZ.cpp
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

// INFERRED: sub_0049fa40 (placeholder name for 0049fa40 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include <boost/any.hpp>
#include "util/Name.h"
#include "AppLeaves2008/DHTMLWindowService2008.h"

namespace RBX
{
	struct SignalArgsReceiver
	{
		virtual ~SignalArgsReceiver();
		virtual void raise(const std::vector<boost::any>& arguments);
	};

	struct SignalArgsOwner
	{
		SignalArgsReceiver* receiver;
	};

	void __fastcall sub_0049fa40(SignalArgsOwner* self, int /*edx*/, std::string a, int b, std::string c)
	{
		std::vector<boost::any> arguments(3);
		arguments[0] = a;
		arguments[1] = b;
		arguments[2] = c;
		self->receiver->raise(arguments);
	}
}

// INFERRED: the target looks like a bound-functor invoker. The argument is a
// pointer to a record whose first field is a call function pointer, whose
// +8 field is a polymorphic helper object, and whose +0x10 field is inline
// data. The call function takes (a1, a2, 32-byte struct by value).

struct FunctorHelper;
typedef void (*HelperOp)(void* src, void* dst, int op);

struct FunctorHelperVtbl {
    HelperOp op;
};

struct FunctorHelper {
    FunctorHelperVtbl* vt;
};

struct BoundArg {
    FunctorHelper* helper;
    int pad4;
    char rest[24];
};

struct BoundFunctor {
    void (*call)(int a1, int a2, BoundArg arg);
    int pad4;
    FunctorHelper* helper;
    int padC;
    char data[16];
};

extern "C" void fn_0055edd0(BoundFunctor** self, int a1, int a2)
{
    BoundFunctor* f = *self;
    BoundArg arg;
    arg.helper = 0;
    if (f->helper) {
        arg.helper = f->helper;
        f->helper->vt->op(f->data, arg.rest, 0);
    }
    f->call(a1, a2, arg);
}
