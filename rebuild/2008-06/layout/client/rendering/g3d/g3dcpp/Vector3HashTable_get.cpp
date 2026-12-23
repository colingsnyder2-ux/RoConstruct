// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// INFERRED: no headers were provided, so G3D::Vector3 and the table layout are declared locally.
namespace G3D
{
struct Vector3 {
    float x, y, z;
    unsigned int hashCode() const;   // resolves to ?hashCode@Vector3@G3D@@QBEIXZ
};
}

// INFERRED: value payload is 16 bytes (node +0x10..+0x20), contents unknown.
struct Vector3HashValue {
    unsigned int data[4];
};

// INFERRED: chained hash node layout from the offsets used in the disassembly.
struct Vector3HashNode {
    unsigned int hash;          // +0x00
    G3D::Vector3 key;           // +0x04
    Vector3HashValue value;        // +0x10
    Vector3HashNode* next;         // +0x20
};

// INFERRED: table has buckets pointer at +8 and bucket count at +0xc.
struct Vector3HashTable {
    unsigned int pad0;
    unsigned int pad1;
    Vector3HashNode** buckets;     // +0x08
    unsigned int numBuckets;    // +0x0c
};

extern "C" Vector3HashValue* __fastcall fn_004e5c10(Vector3HashTable* self, int unusedEdx, const G3D::Vector3* key)
{
    unsigned int h = key->hashCode();
    Vector3HashNode* n = self->buckets[h % self->numBuckets];
    while (n) {
        if (n->hash == h &&
            key->x == n->key.x &&
            key->y == n->key.y &&
            key->z == n->key.z)
            break;
        n = n->next;
    }
    // Note: when not found, n is null and the original returns &n->value (offset 0x10) without a check.
    return &n->value;
}
