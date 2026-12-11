// =============================================================================
// AutoRecover_004e6cf0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/g3d/g3dcpp/AutoRecover_004e6cf0.cpp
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
