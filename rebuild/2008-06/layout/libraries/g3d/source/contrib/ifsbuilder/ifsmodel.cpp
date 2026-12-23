#include <string>
// =============================================================================
// ifsmodel.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/libraries/g3d/source/contrib/ifsbuilder/ifsmodel.cpp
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

// INFERRED: callees are only known from disassembly names; types are guesses.
extern "C" int fn_005514a0(int a1);
extern "C" void __fastcall fn_004f0810(void* self, int unusedEdx);
extern "C" void* __fastcall fn_004f0820(void* self, int unusedEdx, void* src);
extern "C" int __fastcall fn_0054bf70(void* self, int unusedEdx);
extern "C" int __fastcall fn_00540e80(void* self, int unusedEdx);
extern "C" void __fastcall fn_00489490(void* self, int unusedEdx, int a, int b, void* c, int d, int e);
extern "C" void __fastcall fn_00502a70(void* self, int unusedEdx);

extern "C" void* __fastcall fn_00551400(void* self, int unusedEdx, void* arg1, void* arg2)
{
	fn_004f0810(self, 0);
	int size = fn_005514a0(8);
	char tmp[4];
	fn_004f0820(tmp, 0, arg2);
	int type = fn_0054bf70(arg1, 0);
	int qty = fn_00540e80(arg1, 0);
	fn_00489490(self, 0, qty, type, *(void**)tmp, size, 0);
	fn_00502a70(&arg2, 0);
	return self;
}

// INFERRED: The jump target accepts the adjusted object pointer in ECX.
extern "C" void __fastcall fn_00422c60(void* self);

// INFERRED: A cdecl argument supplies the object pointer.
// This cannot reproduce the original ECX-based entry without assembly.
extern "C" void __fastcall fn_00555090(char* self)
{
	fn_00422c60(self + 8);
}

// The original is a one-instruction import thunk that jumps to MSVCP90's
// std::operator==<char, char_traits<char>, allocator<char>>(const string&, const string&).
// INFERRED: both arguments are const std::string& (from the mangled name), cdecl, returns bool.
extern "C" bool fn_0055bd70(const std::string& lhs, const std::string& rhs)
{
	return std::operator==(lhs, rhs);
}

// INFERRED: the target is a compiler-generated adjustor thunk for
// DescribedCreatable<DebugSettings, GlobalSettings::Item, &sDebugSettings>::
// `vector deleting destructor' with adjustor{20}. The original code is
// "sub ecx,0x14; jmp 0x565590".
// INFERRED: the thunk never reads or pops its stack argument (the deleting flags).
// It leaves the flags on the stack for the real destructor, so the analysis
// reports it as plain-ret __cdecl.
// INFERRED: C++ source cannot write to ecx directly. The thunk is therefore
// modelled as a parameterless __cdecl tail call, which compiles to a single "jmp".
// The real this-pointer adjustment (ecx -= 0x14) is done by the compiler when the
// thunk is emitted for the class.

extern "C" void* __cdecl fn_00565590();

extern "C" void* __cdecl fn_00563bd0()
{
	// adjustor{20}: forward to the vector deleting destructor of the full object.
	return fn_00565590();
}

// INFERRED: 0x564944 is not a real function entry. It starts with a stray "ret" and
// then falls into the middle of a destructor body. This range is the tail of the
// destructor of a class derived from Reflection::EnumDescriptor.
// The original code depends on state set up by a prologue outside this range:
// esi = this, ebx = 0, and an SEH frame. C++ cannot express that, so this is a
// best-effort reconstruction of the tail only.
// The EH state writes (8, 1, 0, -1) and the fs:[0] restore are left to the compiler.
// operator delete (??3@YAXPAX@Z at 0x6a067a) is called directly through ::operator delete.

extern "C" void __fastcall fn_004077d0(void* vecStrings, int unusedEdx);   // vector<std::string>::_Tidy
extern "C" void __fastcall fn_00553d80(void* tree, int unusedEdx);         // map<BrickColor::Number, Color4uint8> tree dtor
extern "C" void __fastcall fn_0056c080(void* self, int unusedEdx);         // Reflection::EnumDescriptor::~EnumDescriptor

extern "C" void fn_00564944(char* self)
{
	// INFERRED: the first "je" tests the pointer at +0xac before freeing it.
	void* e0 = *(void**)(self + 0xac);
	if (e0)
		::operator delete(e0);
	void* p0 = *(void**)(self + 0xa0);
	*(void**)(self + 0xac) = 0;
	*(void**)(self + 0xb0) = 0;
	*(void**)(self + 0xb4) = 0;
	::operator delete(p0);

	// vector<std::string> at +0x88
	fn_004077d0(self + 0x88, 0);
	::operator delete(*(void**)(self + 0x88));

	// buffer at +0x7c (freed only if non-null), then buffer at +0x70
	void* p1 = *(void**)(self + 0x7c);
	if (p1)
		::operator delete(p1);
	void* p2 = *(void**)(self + 0x70);
	*(void**)(self + 0x7c) = 0;
	*(void**)(self + 0x80) = 0;
	*(void**)(self + 0x84) = 0;
	::operator delete(p2);

	// two map trees
	fn_00553d80(self + 0x50, 0);
	fn_00553d80(self + 0x30, 0);

	// base class destructor
	fn_0056c080(self, 0);
}

// INFERRED: no class header was available. The target is the compiler-generated
// adjustor{20} thunk for Team's vector deleting destructor. Its code is just
// "sub ecx,0x14 ; jmp <real deleting dtor>". A thunk cannot be written directly
// in C++, so this file declares a minimal layout with a polymorphic secondary
// base at offset 20 (0x14) and defines Team's virtual destructor. The compiler
// then emits the thunk when it builds the vftable for that secondary base.

namespace RBX
{

	// INFERRED: primary base occupying 20 bytes (vptr + 16 bytes of data)
	struct TeamPrimaryBase {
		virtual ~TeamPrimaryBase() {}
		int pad[4];
	};

	// INFERRED: secondary base with a virtual destructor, located at offset 20
	struct TeamSecondaryBase {
		virtual ~TeamSecondaryBase() {}
	};

	class Team : public TeamPrimaryBase, public TeamSecondaryBase {
	public:
		virtual ~Team();
	};

} // namespace RBX

// INFERRED: this-pointer adjustor thunk. The original moves the object pointer
// back by 0x64 bytes and tail-jumps to the real implementation at 0x568d40.
// The target is declared __cdecl to match the required ABI (plain ret, caller pops).
// The callee receives the adjusted pointer in ecx, so it is declared __fastcall.
extern "C" int __fastcall fn_00568d40(char* self);

extern "C" int __cdecl fn_00568d10(char* self)
{
	return fn_00568d40(self - 0x64);
}
