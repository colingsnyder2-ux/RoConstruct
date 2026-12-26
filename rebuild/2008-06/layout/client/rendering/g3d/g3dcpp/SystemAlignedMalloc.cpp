// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <new>
#include <boost/signals/slot.hpp>
#include <G3D/System.h>
#include <G3D/Vector3.h>

struct Vec3Node
{
	unsigned hash;
	float x, y, z;
	int pad[4]; // INFERRED: layout gap up to next pointer at 0x20
	Vec3Node* next;
};

struct Vec3Table
{
	int unk0;
	int unk4;
	Vec3Node** buckets;
	unsigned numBuckets;
	bool contains(const float* v);
};

// G3D::Vector3::hashCode() const
extern "C" unsigned __fastcall fn_005183a0(const float* v, int unusedEdx);

extern "C" bool __fastcall fn_004e5c70(Vec3Table* self, int unusedEdx, const float* v)
{
	unsigned h = fn_005183a0(v, 0);
	Vec3Node* n = self->buckets[h % self->numBuckets];
	while (n)
	{
		if (n->hash == h && v[0] == n->x && v[1] == n->y && v[2] == n->z)
			return true;
		n = n->next;
	}
	return false;
}

// INFERRED: this is a boost::signals slot-style constructor. Layout is a
// shared_ptr<slot_base::data_t> at +0/+4, followed by a function-like member at +8.
struct SlotLike
{
	void* px;  // +0
	void* pn;  // +4
	int fn[4]; // +8 ... (INFERRED: boost::function-like member, size unknown)
};

extern "C" int __fastcall fn_004d8760(void* self, int unusedEdx, int a1, int a2, int a3);
extern "C" int __fastcall fn_00595840(void* self, int unusedEdx);
// data_t::data_t()
// shared_ptr<data_t>::reset(data_t*)

extern "C" SlotLike* __fastcall fn_004d96b0(SlotLike* self, int unusedEdx, const int* arg)
{
	self->px = 0;
	self->pn = 0;
	fn_004d8760(&self->fn[0], 0, arg[0], arg[1], 0);

	void* mem = (void*)::operator new(0x28);
	void* data = 0;
	if (mem)
	{
		::new (mem) boost::signals::detail::slot_base::data_t;
		data = mem;
	}
	((boost::shared_ptr<boost::signals::detail::slot_base::data_t>*)self)
	    ->reset((boost::signals::detail::slot_base::data_t*)(data));
	fn_00595840(self, 0);
	return self;
}

// INFERRED: node layout of a G3D-style hash table node (hash code first, chain link at +0x20)
struct HashNode
{
	unsigned int hashCode;       // +0x00
	unsigned char payload[0x1c]; // +0x04..+0x1f
	HashNode* next;              // +0x20
};

// INFERRED: hash table layout: bucket array at +8, bucket count at +0xc
struct HashTable
{
	int unknown0;
	int unknown4;
	HashNode** buckets;
	int numBuckets;
};

extern "C" void __fastcall fn_004e5d90(HashTable* self, int unusedEdx, unsigned int newCount)
{
	HashNode** oldBuckets = self->buckets;

	self->buckets = (HashNode**)G3D::System::alignedMalloc(newCount * 4, 0x10);
	G3D::System::memset(self->buckets, 0, newCount * 4);

	for (int i = 0; i < self->numBuckets; ++i)
	{
		HashNode* node = oldBuckets[i];
		while (node)
		{
			unsigned int idx = node->hashCode % newCount;
			HashNode* next = node->next;
			node->next = self->buckets[idx];
			self->buckets[idx] = node;
			node = next;
		}
	}

	G3D::System::alignedFree(oldBuckets);
	self->numBuckets = (int)newCount;
}

// INFERRED: layout from disassembly only: MSVC std::map-style red-black tree, lower_bound with (int at +0x18, then address) ordering.
struct TreeNode
{
	TreeNode* left;
	TreeNode* parent;
	TreeNode* right;
	char value[12];
	int key;
	char pad[5];
	char isnil;
};

struct TreeHead
{
	int unused;
	TreeNode* head;
};

struct TreeKey
{
	char pad[0xc];
	int key;
};

struct TreeOwner
{
	char pad[0x18];
	TreeHead* tree;
};

extern "C" TreeNode* __fastcall fn_004e61e0(TreeOwner* self, int unusedEdx, TreeKey* arg)
{
	TreeNode* result = (TreeNode*)self->tree;
	TreeNode* node = result->parent;
	while (!node->isnil)
	{
		if (node->key < arg->key || (node->key == arg->key && (void*)node->value < (void*)arg))
		{
			node = node->right;
		}
		else
		{
			result = node;
			node = node->left;
		}
	}
	return result;
}

// INFERRED: std::map-style lower_bound over an RB tree; layouts from the disassembly only.
struct Fn4e6220Key
{
	char pad[0xc];
	int a;          // +0xc, signed compare
	unsigned int b; // +0x10, unsigned compare
};

struct Fn4e6220Node
{
	Fn4e6220Node* left;
	Fn4e6220Node* parent;
	Fn4e6220Node* right;
	Fn4e6220Key key; // +0xc, 0x14 bytes
	char pad[0x29 - 0x20];
	char isNil; // +0x29
};

struct Fn4e6220Tree
{
	int pad;
	Fn4e6220Node* root; // +4
};

struct Fn4e6220Self
{
	char pad[0x18];
	Fn4e6220Tree* tree;
};

extern "C" Fn4e6220Node* __fastcall fn_004e6220(Fn4e6220Self* self, int unusedEdx, Fn4e6220Key* k)
{
	Fn4e6220Node* result = (Fn4e6220Node*)self->tree;
	Fn4e6220Node* n = self->tree->root;
	while (!n->isNil)
	{
		const Fn4e6220Key* nk = &n->key;
		bool less;
		if (nk->b != k->b)
			less = nk->b < k->b;
		else if (nk->a != k->a)
			less = nk->a < k->a;
		else
			less = (const void*)nk < (const void*)k;
		if (less)
		{
			n = n->right;
		}
		else
		{
			result = n;
			n = n->left;
		}
	}
	return result;
}

// INFERRED: this looks like a post-increment iterator over a chained hash table.
// It copies the old state to the return slot, then advances to the next node
// (offset 0x20) or to the next non-empty bucket.
struct HashNodeE6C30
{
	char pad[0x20];
	HashNodeE6C30* next;
};

struct HashIterE6C30
{
	int index;               // 0x00 current bucket
	HashNodeE6C30* node;     // 0x04 current node
	int field8;              // 0x08
	int bucketCount;         // 0x0c
	HashNodeE6C30** buckets; // 0x10
	int endFlag;             // 0x14 (low byte set to 1 at end)
};

extern "C" HashIterE6C30* __fastcall fn_004e6c30(
    HashIterE6C30* self, int unusedEdx, HashIterE6C30* out, int unusedPostfix)
{
	out->index = self->index;
	out->node = self->node;
	out->field8 = self->field8;
	out->bucketCount = self->bucketCount;
	out->buckets = self->buckets;
	out->endFlag = self->endFlag;

	HashNodeE6C30* n = self->node->next;
	self->node = n;
	if (n == 0)
	{
		int count = self->bucketCount;
		for (;;)
		{
			++self->index;
			if (self->index >= count)
			{
				*(unsigned char*)&self->endFlag = 1;
				break;
			}
			n = self->buckets[self->index];
			self->node = n;
			if (n != 0)
				break;
		}
	}
	return out;
}

// INFERRED: hash-table style iterator, post-increment returning the old value
// via a hidden return pointer. Layout deduced from field offsets.
struct HNode
{
	char pad[0x18];
	HNode* next;
};

struct HIter
{
	int bucket;      // +0
	HNode* node;     // +4
	int f8;          // +8
	int bucketCount; // +0xc
	HNode** buckets; // +0x10

	union {
		int raw;
		unsigned char atEnd;
	} flag; // +0x14
};

extern "C" HIter* __fastcall fn_004e6c90(HIter* self, int unusedEdx, HIter* ret, int dummy)
{
	ret->bucket = self->bucket;
	ret->node = (HNode*)self->node;
	ret->f8 = self->f8;
	ret->bucketCount = self->bucketCount;
	ret->buckets = self->buckets;
	ret->flag.raw = self->flag.raw;

	self->node = self->node->next;
	if (self->node == 0)
	{
		int count = self->bucketCount;
		for (;;)
		{
			++self->bucket;
			if (self->bucket >= count)
			{
				self->flag.atEnd = 1;
				break;
			}
			self->node = self->buckets[self->bucket];
			if (self->node != 0)
				break;
		}
	}
	return ret;
}

// INFERRED: no headers were provided, so G3D::Vector3 and the table layout are declared locally.

// INFERRED: value payload is 16 bytes (node +0x10..+0x20), contents unknown.
struct Vector3HashValue
{
	unsigned int data[4];
};

// INFERRED: chained hash node layout from the offsets used in the disassembly.
struct Vector3HashNode
{
	unsigned int hash;      // +0x00
	G3D::Vector3 key;       // +0x04
	Vector3HashValue value; // +0x10
	Vector3HashNode* next;  // +0x20
};

// INFERRED: table has buckets pointer at +8 and bucket count at +0xc.
struct Vector3HashTable
{
	unsigned int pad0;
	unsigned int pad1;
	Vector3HashNode** buckets; // +0x08
	unsigned int numBuckets;   // +0x0c
};

extern "C" Vector3HashValue* __fastcall fn_004e5c10(Vector3HashTable* self, int unusedEdx, const G3D::Vector3* key)
{
	unsigned int h = key->hashCode();
	Vector3HashNode* n = self->buckets[h % self->numBuckets];
	while (n)
	{
		if (n->hash == h && key->x == n->key.x && key->y == n->key.y && key->z == n->key.z)
			break;
		n = n->next;
	}
	// Note: when not found, n is null and the original returns &n->value (offset 0x10) without a check.
	return &n->value;
}
