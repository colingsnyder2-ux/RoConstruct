// =============================================================================
// Unit_00562530.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/Unit_00562530.cpp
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

struct StringCore {
    unsigned char data[24];
    unsigned int capacity;
};

extern StringCore* (__thiscall *copyString)(StringCore*, const StringCore&);

struct String : StringCore {
    unsigned int extra;
    String(const String&);
};

inline String::String(const String& s)
{
    copyString(this, s);
    extra = s.extra;
}

struct Stream {
    unsigned char data[140];
};

struct StringStream : Stream {
    StringStream(const StringCore&, int, Stream*&);
    ~StringStream();
};

struct FileStream : Stream {
    FileStream(const char*, int, int, Stream*&);
    ~FileStream();
};

extern Stream* (__thiscall *constructStringStream)(
    StringStream*, const StringCore&, int, int);
extern void (__thiscall *destroyStringStream)(StringStream*);
extern Stream* (__thiscall *constructFileStream)(
    FileStream*, const char*, int, int, int);
extern void (__thiscall *destroyFileStream)(FileStream*);

inline StringStream::StringStream(const StringCore& text, int mode, Stream*& result)
{
    result = constructStringStream(this, text, mode, 1);
}

inline StringStream::~StringStream()
{
    destroyStringStream(this);
}

inline FileStream::FileStream(const char* path, int mode, int share, Stream*& result)
{
    result = constructFileStream(this, path, mode, share, 1);
}

inline FileStream::~FileStream()
{
    destroyFileStream(this);
}

struct Callable {
    unsigned char data[24];
};

typedef void (__cdecl *Manager)(Callable*, Callable*, int);

struct Callback {
    Manager* manager;
    unsigned int reserved;
    Callable callable;
    void read(int, Stream*);
    ~Callback();
};

inline Callback::~Callback()
{
    Manager* table = manager;
    if (table) {
        Manager destroy = *table;
        if (destroy)
            destroy(&callable, &callable, 1);
    }
}

struct Resource {
    StringCore* text;
    unsigned int reserved;
    StringCore* filename;
};

struct S {
    Resource* find(String, int, Callback*);
    void f(const String&, Callback);
};

void S::f(const String& name, Callback callback)
{
    Resource* resource = find(name, 1, &callback);
    if (resource) {
        Stream* result;
        if (resource->text) {
            StringStream stream(*resource->text, 1, result);
            callback.read(1, result);
        } else {
            StringCore* filename = resource->filename;
            const char* path;
            if (filename->capacity >= 16)
                path = *reinterpret_cast<const char**>(filename->data + 4);
            else
                path = reinterpret_cast<const char*>(filename->data + 4);
            FileStream stream(path, 33, 64, result);
            callback.read(1, result);
        }
    }
}
