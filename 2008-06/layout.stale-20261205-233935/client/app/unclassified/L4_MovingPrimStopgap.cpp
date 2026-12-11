// =============================================================================
// L4_MovingPrimStopgap.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/L4_MovingPrimStopgap.cpp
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

#include <set>
#include <G3D/Array.h>
#pragma float_control(precise, off)

extern "C" void (__cdecl *invalid_parameter)();
extern float threshold;

struct Primitive;
struct Assembly;

struct Properties {
    char padding[0x28];
    float value;
};

struct Link {
    char padding[0x1c];
    Assembly* assembly;
};

struct __declspec(align(8)) PrimIterator {
    Primitive* current;
    int state;
    void advance();
};

struct Assembly {
    Properties* properties();
};

struct Primitive {
    char padding[0x24];
    Link* link;
    PrimIterator begin();
    PrimIterator end();
    Properties* properties();
};

struct Instance {
 virtual void slot0();virtual int kind();int unused;Instance* parent;
 char padding0[0x114];
 std::set<Primitive*> primitives;
};
typedef G3D::Array<Primitive*> Array;
struct S {
    char padding[0x88];
    Instance* instance;
    void f(Array*);
};

void S::f(Array* output)
{
    Instance* root = instance;
    while (root->kind() != 5)
        root = root->parent;

    for(std::set<Primitive*>::iterator it=root->primitives.begin();it!=root->primitives.end();++it) {
        Primitive* primitive=*it;
        if(primitive->link->assembly->properties()->value < threshold) {
            PrimIterator last=primitive->end();
            PrimIterator current=primitive->begin();
            while(current.current!=last.current) {
                Primitive* value=current.current;
                if(value->properties()->value < threshold) output->append(value);
                current.advance();
            }
        }
    }
}
