#pragma optimize("g", off)
struct HuffmanEncodingTreeNode;
namespace DataStructures {
template <class T> struct CircularLinkedList { CircularLinkedList(); };
}
extern DataStructures::CircularLinkedList<HuffmanEncodingTreeNode*> g_00973928;
extern "C" int __cdecl atexit(void (__cdecl *fn)(void));
extern "C" void __cdecl fn_007fc670(void);

// INFERRED: static-initializer for a global CircularLinkedList instance
extern "C" void fn_007f2700(void)
{
    g_00973928.CircularLinkedList<HuffmanEncodingTreeNode*>::CircularLinkedList();
    atexit(fn_007fc670);
}

#include <stdlib.h>

namespace G3D {
// INFERRED: minimal declaration; only the out-of-line default ctor is referenced
// (??0CoordinateFrame@G3D@@QAE@XZ at 0x4782d0).
class CoordinateFrame {
public:
    CoordinateFrame();
private:
    float storage[12];
};
}

// INFERRED: global G3D::CoordinateFrame object at 0x97386c
extern G3D::CoordinateFrame g_009738ac;
// INFERRED: exit-time destructor thunk for the global above (0x7fc640)
extern "C" void __cdecl fn_007fc6d0(void);

#pragma optimize("g", off)
extern "C" void fn_007f27c0(void)
{
    g_009738ac.G3D::CoordinateFrame::CoordinateFrame();
    atexit(fn_007fc6d0);
}

namespace boost {
    // ?call_once@boost@@YAXP6AXXZAAJ@Z
    void call_once(void (*func)(), long& flag);
}

// INFERRED: one-time init routine at 0x54ab60
extern "C" void fn_0054ab60();

// INFERRED: once-flag guarding the init
extern "C" long g_00973984;

// INFERRED: singleton pointer filled in by the init routine
extern "C" void* g_0097db44;

#pragma optimize("", off)

// INFERRED: singleton-style accessor: run one-time init guarded by the flag,
// then return the stored pointer.
extern "C" void* fn_0054ab40()
{
    boost::call_once(fn_0054ab60, g_00973984);
    return g_0097db44;
}
