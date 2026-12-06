// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS

// INFERRED: hash-table iterator (bucket index, node, bucket count, bucket array, end flag); postfix ++ returns old state in *out.
struct HashNode {
    int pad[5];
    HashNode* next; // 0x14
};

struct HashIter {
    int bucket;         // 0x00
    HashNode* node;     // 0x04
    int f8;             // 0x08
    int bucketCount;    // 0x0c
    HashNode** buckets; // 0x10
    union {
        int f14;
        char done;      // 0x14
    };
};

extern "C" HashIter* __fastcall fn_004e6cf0(HashIter* self, int unusedEdx, HashIter* out, int unusedPostfix)
{
    HashIter old = *self;
    *out = old;

    HashNode* n = self->node->next;
    self->node = n;
    while (!n) {
        ++self->bucket;
        if (self->bucket >= self->bucketCount) {
            self->done = 1;
            break;
        }
        n = self->buckets[self->bucket];
        self->node = n;
    }
    return out;
}
