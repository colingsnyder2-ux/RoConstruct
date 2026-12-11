// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// 007f27c0 NOT BYTE-EXACT 28 (27 B with optimize gt off; diverges at insn 2)
// STOPGAP static initializers (X5): 007f27c0 (RakNet huffman list global), 007f5c30 (jmp 005c8aa0 initializer),
// 007f5c40 (jmp 005c8b00 initializer), 007f42f0/007f4310 skipped (Name::declare, layout-compile owns).
// INFERRED: the two jmp-only initializers are void ctors of empty globals that tail-call the CS-getter functions.
namespace DataStructures {
template <class T> struct CircularLinkedList {
	__declspec(noinline) CircularLinkedList();
	__declspec(noinline) ~CircularLinkedList();
	void* root; void* pos; void* last;
};
template <class T> CircularLinkedList<T>::CircularLinkedList() { root = 0; pos = 0; last = 0; }
}
struct HuffmanEncodingTreeNode;
template <class T> DataStructures::CircularLinkedList<T>::~CircularLinkedList() {}
template struct DataStructures::CircularLinkedList<HuffmanEncodingTreeNode*>;
#pragma optimize("gt", off)
DataStructures::CircularLinkedList<HuffmanEncodingTreeNode*> g_huffmanList;
#pragma optimize("g", on)

void sub_005c8aa0(); void sub_005c8b00();
struct InitA { InitA() { sub_005c8aa0(); } };
struct InitB { InitB() { sub_005c8b00(); } };
static InitA g_initA;
static InitB g_initB;
