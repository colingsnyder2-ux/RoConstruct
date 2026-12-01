// =============================================================================
// AutoRecover_006829a0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_006829a0.cpp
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

#include <new>

// INFERRED: no headers were provided, so the minimal Ogre-style declarations
// needed by this function are declared locally. The virtual slot order is
// taken from the vtable offsets used in the disassembly.

// INFERRED: the disassembly pushes only one argument (0x38) although the
// inferred prototype lists 8 arguments, so it is declared with one argument.
extern "C" void* fn_006a0920(int size);

namespace Ogre
{

class HardwareVertexBuffer;

class __declspec(dllimport) HardwareVertexBufferSharedPtr {
public:
    HardwareVertexBufferSharedPtr& operator=(const HardwareVertexBufferSharedPtr& r);
    virtual ~HardwareVertexBufferSharedPtr();
private:
    // INFERRED: 16-byte shared pointer layout (vtable, rep, use count, mutex)
    void* pRep;
    unsigned* pUseCount;
    void* pMutex;
};

class VertexDeclaration {
public:
    virtual ~VertexDeclaration() {}
    virtual const void* addElement(unsigned short source, unsigned offset, int type, int semantic, unsigned short index);
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual unsigned getVertexSize(unsigned short source);
};

class VertexBufferBinding {
public:
    virtual ~VertexBufferBinding() {}
    virtual void setBinding(unsigned short index, const HardwareVertexBufferSharedPtr& buf);
};

class __declspec(dllimport) VertexData {
public:
    VertexData();
    VertexDeclaration* vertexDeclaration;
    VertexBufferBinding* vertexBufferBinding;
    unsigned vertexStart;
    unsigned vertexCount;
    char pad[0x38 - 0x10];
};

class __declspec(dllimport) VertexElement {
public:
    static unsigned getTypeSize(int type);
};

class HardwareBufferManagerBase {
public:
    virtual ~HardwareBufferManagerBase() {}
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual HardwareVertexBufferSharedPtr createVertexBuffer(unsigned vertexSize, unsigned numVerts, int usage, bool useShadowBuffer);
};

class __declspec(dllimport) HardwareBufferManager : public HardwareBufferManagerBase {
public:
    static HardwareBufferManager& getSingleton();
};

} // namespace Ogre

struct VertexHolder {
    char pad0[0x10];
    Ogre::VertexData* vertexData;               // +0x10
    int count;                                  // +0x14
    char flag;                                  // +0x18
    char pad1[0x24 - 0x19];
    Ogre::HardwareVertexBufferSharedPtr buffer; // +0x24
};

extern "C" void __fastcall fn_006829a0(VertexHolder* self, int unusedEdx, int numVerts)
{
    void* mem = fn_006a0920(0x38);
    Ogre::VertexData* vd = 0;
    if (mem)
        vd = new (mem) Ogre::VertexData();
    self->vertexData = vd;
    vd->vertexStart = 0;

    Ogre::VertexDeclaration* decl = self->vertexData->vertexDeclaration;
    decl->addElement(0, 0, 2, 1, 0);
    unsigned offset = Ogre::VertexElement::getTypeSize(2);
    decl->addElement(0, offset, 4, 5, 0);
    offset += Ogre::VertexElement::getTypeSize(4);
    decl->addElement(0, offset, 1, 7, 0);

    Ogre::HardwareBufferManager& mgr = Ogre::HardwareBufferManager::getSingleton();
    self->buffer = mgr.createVertexBuffer(decl->getVertexSize(0), numVerts, 0xe, false);

    self->vertexData->vertexBufferBinding->setBinding(0, self->buffer);
    self->flag = 0;
    self->count = 4;
}
