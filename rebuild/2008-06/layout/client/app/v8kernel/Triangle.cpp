// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// INFERRED: this is std::_Tree::_Lrotate (red-black tree left rotation) from the MSVC 2008 STL.
// INFERRED: fn_0054c630 is _Right, fn_00541da0 is _Left, fn_0054c640 is _Parent,
// INFERRED: fn_00541d90 is _Isnil, and fn_005423f0 is _Root.
// INFERRED: the disassembly pushes one stack argument for fn_0054c630 and fn_00541da0, so they

extern "C" int* fn_0054c630(int node);

// INFERRED: 8-byte value returned via out pointer (arg1); arg2 unused. Callee is SortedVertex ctor (reset of *this).

// Derived std::logic_error-style exception ctor: base ctor, then store derived vtable.
struct LogicErrorDerived;

// std::logic_error::logic_error(const std::string&), __thiscall, 1 stack arg

// INFERRED: vtable of the derived exception class (unknown global, address-named)
extern "C" char g_0080b128[];

// INFERRED: no class header was provided, so a minimal local declaration of
// Wml::ConvexHull2<float>::SortedVertex stands in for it. The real layout is
// unknown. The callee at 0x5446d0 carries the same mangled name as the target
// in the disassembly comment; it is probably a member sub-object constructor
// (for example Vector2<float>), so it is declared as a plain extern "C" helper.

namespace Wml
{
	template<class Real>
	class ConvexHull2;

	template<>
	class ConvexHull2<float>
	{
	public:
		class SortedVertex
		{
		public:
			SortedVertex();

			// INFERRED: member layout
			float m_fPoint[2];
			int m_iIndex;
		};
	};
}

// INFERRED: both callees pop one stack arg at the call site (add esp,4), so they are declared with one cdecl arg.
extern "C" int* fn_0054c630(int a1);

// INFERRED: the target bytes use the unoptimized frame style (push ebp, local
// copy of this at [ebp-4]), so optimization is turned off for this file with
// #pragma optimize. The pragma is deliberately never restored, so the
// compiler-generated scalar deleting destructor is emitted unoptimized too.
// INFERRED: no native header for WmlConvexHull3 was shown, so a minimal
// Triangle declaration is defined here.
#pragma optimize("", off)

namespace Wml
{
	template<class Real>
	class ConvexHull3
	{
	public:
		class Triangle
		{
		public:
			Triangle() : m_iV0(0), m_iV1(0), m_iV2(0) {}

			// INFERRED: destructor is out-of-line in the original (the deleting
			// destructor calls it; the linker folded it with RbxSubMesh::~RbxSubMesh).
			virtual ~Triangle();
			int m_iV0, m_iV1, m_iV2;
		};
	};

	template<class Real>
	ConvexHull3<Real>::Triangle::~Triangle()
	{
	}

	// Explicit instantiation forces emission of the vtable and the
	// scalar deleting destructor for ConvexHull3<float>::Triangle.
	template class ConvexHull3<float>;
	template class ConvexHull3<float>::Triangle;
}
