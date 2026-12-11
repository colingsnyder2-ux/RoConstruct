// =============================================================================
// Z3_Vector3ItemStopgap.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/Z3_Vector3ItemStopgap.cpp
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

#include <G3D/Vector3.h>
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
// from server: 83% by king_originala
extern const unsigned int primaryTable[];
extern const unsigned int secondaryTable[];
extern const unsigned int tertiaryTable[];
extern const char axis0[];
extern const char axis1[];
extern const char axis2[];

struct Text {
    char storage[0x60];
};

extern void (__thiscall *assignText)(Text*, const char*);

struct Primary {virtual ~Primary();char padding[0x1c];};
struct Secondary {virtual ~Secondary();char padding[0x88];Text text;};
struct Tertiary {virtual ~Tertiary();char padding[0x20];};
struct PropertyItem : Primary,Secondary,Tertiary {PropertyItem(void*,int);virtual ~PropertyItem();};

struct Vector3Item : PropertyItem {
    virtual ~Vector3Item();
    int axis;
    G3D::Vector3 vector;

    Vector3Item(void* argument, int value, int selectedAxis);
};

Vector3Item::Vector3Item(void* argument, int value, int selectedAxis)
    : PropertyItem(argument, value),
      axis(selectedAxis),
      vector()
{

    switch (selectedAxis) {
    case 0:
        assignText(&text, axis0);
        break;
    case 1:
        assignText(&text, axis1);
        break;
    case 2:
        assignText(&text, axis2);
        break;
    }
}
