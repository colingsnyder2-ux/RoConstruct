// =============================================================================
// AutoRecover_0045c680.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0045c680.cpp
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

#include <stddef.h>

namespace G3D
{

class System {
public:
    static void free(void* p);
    static void alignedFree(void* p);
};

class Texture;
template <class T> class ReferenceCountedPointer;

namespace TextureManager
{
class TextureArgs;
}

template <class Key, class Value>
class Table {
public:
    // INFERRED: sizes from node layout (entry at +8, next at +0x48); Entry dtor is out of line (0x45b640)
    class Entry {
    public:
        char data[0x40];
        ~Entry();
    };

    class Node {
    public:
        size_t hashCode;
        size_t pad; // INFERRED: fills offset 4 so entry sits at +8
        Entry entry;
        Node* next;

        void destroy() {
            entry.~Entry();
            System::free(this);
        }
    };

private:
    size_t pad0; // INFERRED: member at +0 is untouched here; the disassembly puts _size at +4
    size_t _size;
    Node** bucket;
    size_t numBuckets;

    void freeMemory();
};

template <class Key, class Value>
void Table<Key, Value>::freeMemory() {
    for (int b = 0; b < (int)numBuckets; ++b) {
        Node* node = bucket[b];
        while (node != NULL) {
            Node* n = node->next;
            node->destroy();
            node = n;
        }
    }
    System::alignedFree(bucket);
    bucket = NULL;
    numBuckets = 0;
    _size = 0;
}

template class Table<TextureManager::TextureArgs, ReferenceCountedPointer<Texture> >;

} // namespace G3D
