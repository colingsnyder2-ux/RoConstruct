// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS
#pragma optimize("g", off)

#include <new>

struct HuffmanEncodingTreeNode;

namespace DataStructures {
template <class T>
struct CircularLinkedList {
    CircularLinkedList();
};
}

// INFERRED: Object at 0x009738ac has this constructor's specialization.
extern "C" DataStructures::CircularLinkedList<HuffmanEncodingTreeNode*> g_009738ac;
extern "C" void __cdecl fn_007fc6d0();
extern "C" int __cdecl atexit(void (__cdecl*)());

extern "C" void __cdecl fn_007f27c0()
{
    new (&g_009738ac) DataStructures::CircularLinkedList<HuffmanEncodingTreeNode*>();
    atexit(fn_007fc6d0);
}
