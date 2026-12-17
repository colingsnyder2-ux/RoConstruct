// =============================================================================
// AddrRange_00544000-00545fff.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/templates/AddrRange_00544000-00545fff.cpp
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

// INFERRED: this is std::_Tree::_Lrotate (red-black tree left rotation) from the MSVC 2008 STL.
// INFERRED: fn_0054c630 is _Right, fn_00541da0 is _Left, fn_0054c640 is _Parent,
// INFERRED: fn_00541d90 is _Isnil, and fn_005423f0 is _Root.
// INFERRED: the disassembly pushes one stack argument for fn_0054c630 and fn_00541da0, so they

extern "C" int* fn_0054c630(int node);
extern "C" int* fn_00541da0(int node);
extern "C" char* fn_00541d90(int node);
extern "C" int* fn_0054c640(int node);
extern "C" int* __fastcall fn_005423f0(void* self, int unusedEdx);

extern "C" void __fastcall fn_00544070(void* self, int unusedEdx, int wherenode)
{
	int pnode = *fn_0054c630(wherenode);

	*fn_0054c630(wherenode) = *fn_00541da0(pnode);

	if (*fn_00541d90(*fn_00541da0(pnode)) == 0)
		*fn_0054c640(*fn_00541da0(pnode)) = wherenode;

	*fn_0054c640(pnode) = *fn_0054c640(wherenode);

	if (wherenode == *fn_005423f0(self, 0))
		*fn_005423f0(self, 0) = pnode;
	else if (wherenode == *fn_00541da0(*fn_0054c640(wherenode)))
		*fn_00541da0(*fn_0054c640(wherenode)) = pnode;
	else
		*fn_0054c630(*fn_0054c640(wherenode)) = pnode;

	*fn_00541da0(pnode) = wherenode;
	*fn_0054c640(wherenode) = pnode;
}

// INFERRED: 8-byte value returned via out pointer (arg1); arg2 unused. Callee is SortedVertex ctor (reset of *this).
extern "C" void __fastcall fn_005428f0(void* self, int unusedEdx);

extern "C" int* __fastcall fn_00544570(int* self, int unusedEdx, int* out, int unused)
{
	int a = self[0];
	int b = self[1];
	fn_005428f0(self, 0);
	out[0] = a;
	out[1] = b;
	return out;
}

// Derived std::logic_error-style exception ctor: base ctor, then store derived vtable.
struct LogicErrorDerived;

// std::logic_error::logic_error(const std::string&), __thiscall, 1 stack arg
extern "C" LogicErrorDerived* __fastcall fn_00402420(LogicErrorDerived* self, int unusedEdx, const void* msg);

// INFERRED: vtable of the derived exception class (unknown global, address-named)
extern "C" char g_0080b128[];

extern "C" LogicErrorDerived* __fastcall fn_004024a0(LogicErrorDerived* self, int unusedEdx, const void* msg)
{
	fn_00402420(self, 0, msg);
	*(const void**)self = g_0080b128;
	return self;
}

// INFERRED: no class header was provided, so a minimal local declaration of
// Wml::ConvexHull2<float>::SortedVertex stands in for it. The real layout is
// unknown. The callee at 0x5446d0 carries the same mangled name as the target
// in the disassembly comment; it is probably a member sub-object constructor
// (for example Vector2<float>), so it is declared as a plain extern "C" helper.

extern "C" void __fastcall fn_005446d0(void* self, int unusedEdx);

namespace Wml
{

	template <class Real>
	class ConvexHull2;

	template <>
	class ConvexHull2<float>
	{
	public:
		class SortedVertex
		{
		public:
			SortedVertex();

			// INFERRED: member layout
			float m_fPoint[2];
			int   m_iIndex;
		};
	};

}

// INFERRED: both callees pop one stack arg at the call site (add esp,4), so they are declared with one cdecl arg.
extern "C" int* fn_0054c630(int a1);
extern "C" char* fn_00542e00(int a1);

// INFERRED: node is a pointer-sized handle. fn_0054c630 returns a pointer to its next link.
extern "C" int fn_005450f0(int node)
{
	while (*fn_00542e00(*fn_0054c630(node)) == 0)
		node = *fn_0054c630(node);
	return node;
}

// INFERRED: the target bytes use the unoptimized frame style (push ebp, local
// copy of this at [ebp-4]), so optimization is turned off for this file with
// #pragma optimize. The pragma is deliberately never restored, so the
// compiler-generated scalar deleting destructor is emitted unoptimized too.
// INFERRED: no native header for WmlConvexHull3 was shown, so a minimal
// Triangle declaration is defined here.
#pragma optimize("", off)

namespace Wml
{

	template <class Real>
	class ConvexHull3 {
	public:
		class Triangle {
		public:
			Triangle() : m_iV0(0), m_iV1(0), m_iV2(0) {}
			// INFERRED: destructor is out-of-line in the original (the deleting
			// destructor calls it; the linker folded it with RbxSubMesh::~RbxSubMesh).
			virtual ~Triangle();
			int m_iV0, m_iV1, m_iV2;
		};
	};

	template <class Real>
	ConvexHull3<Real>::Triangle::~Triangle()
	{
	}

	// Explicit instantiation forces emission of the vtable and the
	// scalar deleting destructor for ConvexHull3<float>::Triangle.
	template class ConvexHull3<float>;
	template class ConvexHull3<float>::Triangle;

}
