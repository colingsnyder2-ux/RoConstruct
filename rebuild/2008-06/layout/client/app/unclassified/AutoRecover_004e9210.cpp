// =============================================================================
// AutoRecover_004e9210.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_004e9210.cpp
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
    static void* malloc(size_t n);
};
}

// INFERRED: 16-byte value with a vptr, copy-constructed by fn_004e7880 and destroyed by fn_004d7e30.
struct TblValue;
extern "C" int __fastcall fn_004e7880(void* self, int unusedEdx, int a1);
extern "C" int __fastcall fn_004d7e30(void* self, int unusedEdx);

struct TblValue {
    int d[3];
    virtual void anchor() {}
    TblValue(const TblValue& o) { fn_004e7880(this, 0, (int)&o); }
};

// INFERRED: hash node of G3D::Table: hash, key, value, next (0x1c bytes)
struct TblNode {
    unsigned hashCode;
    unsigned key;
    TblValue value;
    TblNode* next;
};

// INFERRED: G3D::Table layout
struct TblTable {
    int pad0;
    int _size;
    TblNode** bucket;
    unsigned numBuckets;
};

// node constructor: (key, value by value, hash, next)
extern "C" int __fastcall fn_004e8880(void* self, int unusedEdx, unsigned key, TblValue value, unsigned hash, TblNode* next);
extern "C" void __fastcall fn_004e5e10(void* self, int unusedEdx, int newSize);

extern "C" void __fastcall fn_004e9210(TblTable* self, int unusedEdx, const unsigned* key, const TblValue* value)
{
    unsigned code = *key;
    unsigned b = code % self->numBuckets;
    TblNode* node = self->bucket[b];

    if (node == 0) {
        TblNode* n = (TblNode*)G3D::System::malloc(sizeof(TblNode));
        if (n) {
            fn_004e8880(n, 0, *key, *value, code, (TblNode*)0);
            self->bucket[b] = n;
        } else {
            self->bucket[b] = 0;
        }
        ++self->_size;
        return;
    }

    int len = 1;
    bool allSame = true;
    do {
        allSame = allSame && (code == node->hashCode);
        if (code == node->hashCode && node->key == code) {
            if (&node->value != value) {
                fn_004d7e30(&node->value, 0);
                fn_004e7880(&node->value, 0, (int)value);
            }
            return;
        }
        node = node->next;
        ++len;
    } while (node);

    if (!allSame && len > 5 && (int)self->numBuckets < self->_size * 20) {
        fn_004e5e10(self, 0, (int)(self->numBuckets * 2 + 1));
    }

    b = code % self->numBuckets;
    TblNode* n = (TblNode*)G3D::System::malloc(sizeof(TblNode));
    if (n) {
        fn_004e8880(n, 0, *key, *value, code, self->bucket[b]);
        self->bucket[b] = n;
    } else {
        self->bucket[b] = 0;
    }
    ++self->_size;
}
