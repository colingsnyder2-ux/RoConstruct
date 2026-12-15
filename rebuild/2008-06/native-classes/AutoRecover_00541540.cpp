// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS

// INFERRED: this is std::vector<ConvexClipper<float>::Vertex>::_Ufill(dest, count, val),
// returning dest + count. Vertex is 4 bytes (the return uses a *4 scale).
// The allocator lives at this+8; the debug-iterator proxy is not modelled.
struct Vertex
{
    int v;
};

struct VertexAllocator
{
    char dummy;
};

struct VertexVector
{
    int pad0;
    int pad1;
    VertexAllocator alloc; // at +8
};

// std::_Uninit / unchecked_uninitialized_fill_n<Vertex*, unsigned, Vertex, allocator<Vertex>>
#include <memory>
// 00545f50: stdext::unchecked_uninitialized_fill_n for ConvexClipper<float>::Vertex (registry mangled name).
namespace Wml { template <class Real> class ConvexClipper { public: class Vertex { public: int v; }; }; }

extern "C" Vertex* __fastcall fn_00541540(VertexVector* self, int unusedEdx, Vertex* first, unsigned int count, const Vertex* val)
{
    stdext::unchecked_uninitialized_fill_n(reinterpret_cast<Wml::ConvexClipper<float>::Vertex*>(first), count, *reinterpret_cast<const Wml::ConvexClipper<float>::Vertex*>(val), *reinterpret_cast<std::allocator<Wml::ConvexClipper<float>::Vertex>*>(&self->alloc)); // 00545f50
    return first + count;
}
