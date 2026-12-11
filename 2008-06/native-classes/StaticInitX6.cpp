// native-flags: /Od /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// STOPGAP 007f27c0 static initializer for RakNet CircularLinkedList<HuffmanEncodingTreeNode*> global (X6).
namespace DataStructures {
template <class T> struct CircularLinkedList {
	__declspec(noinline) CircularLinkedList(); __declspec(noinline) ~CircularLinkedList();
	void* root; void* pos; void* last;
};
template <class T> CircularLinkedList<T>::CircularLinkedList() { root = 0; pos = 0; last = 0; }
template <class T> CircularLinkedList<T>::~CircularLinkedList() {}
}
struct HuffmanEncodingTreeNode;
template struct DataStructures::CircularLinkedList<HuffmanEncodingTreeNode*>;
DataStructures::CircularLinkedList<HuffmanEncodingTreeNode*> g_huffmanList;
