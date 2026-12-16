// =============================================================================
// 004e81d0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/004e81d0.cpp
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

// from server: 100% by king_originala
extern int liveCount;

struct Resource {
	void release(void*);
};

struct Base {
	virtual void function();
	~Base();
};

struct TextureBase {
	virtual void function();
	~TextureBase();
};

struct Texture : TextureBase {
	virtual void function();
	void cleanup();
	~Texture();
};

struct __declspec(novtable) Holder : Base {
	unsigned char reserved0[8];
	Resource* resource;
	void* allocation;
	unsigned char reserved1[12];
	Texture texture;

	~Holder();
};

inline Base::~Base()
{
}

inline TextureBase::~TextureBase()
{
}

inline Texture::~Texture()
{
	cleanup();
}

Holder::~Holder()
{
	--liveCount;
	if (allocation)
		resource->release(allocation);
}
