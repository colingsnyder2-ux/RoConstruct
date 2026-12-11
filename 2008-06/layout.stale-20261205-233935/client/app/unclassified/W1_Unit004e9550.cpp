// =============================================================================
// W1_Unit004e9550.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/W1_Unit004e9550.cpp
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

void* __cdecl operator new(unsigned int);
void __cdecl operator delete(void*);

struct Value {
    unsigned int data[3];

    Value(const Value& other) { copy(other); }
    virtual ~Value();

    void copy(const Value&);
    void clear();
};

struct Node {
    unsigned int key;
    unsigned int hash;
    Value value;
    Node* next;

    Node(unsigned int, Value, unsigned int, Node*);
};

struct Table {
    unsigned int reserved;
    int count;
    Node** buckets;
    int bucketCount;

    void resize(int);
    void set(const unsigned int&, const Value&);
};

void Table::set(const unsigned int& key, const Value& value)
{
    unsigned int hash = key;
    unsigned int bucket = hash % bucketCount;
    Node* node = buckets[bucket];

    if (!node) {
        buckets[bucket] = new Node(key, value, hash, 0);
        ++count;
        return;
    }

    int length = 1;
    bool sameHash = true;

    do {
        sameHash = sameHash && hash == node->key;

        if (hash == node->key && node->hash == hash) {
            Value* destination = &node->value;
            if (destination != &value) {
                destination->clear();
                destination->copy(value);
            }
            return;
        }

        node = node->next;
        ++length;
    } while (node);

    if ((length > 5) & !sameHash) {
        if (bucketCount < count * 20)
            resize(bucketCount * 2 + 1);
    }

    bucket = hash % bucketCount;
    buckets[bucket] = new Node(key, value, hash, buckets[bucket]);
    ++count;
}
