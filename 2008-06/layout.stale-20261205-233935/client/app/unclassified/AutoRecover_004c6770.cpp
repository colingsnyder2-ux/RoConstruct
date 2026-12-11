// =============================================================================
// AutoRecover_004c6770.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_004c6770.cpp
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

// INFERRED: boost multi_index ordered_index_node_impl style rotate_left
// with compressed parent/colour word (low bit = colour).
struct OINode;

struct OIParentRef {
    unsigned int* pc;

    OINode* pointer() const { return (OINode*)(*pc & 0xfffffffeu); }

    OIParentRef& operator=(OINode* p) {
        *pc = (unsigned int)p | (*pc & 1u);
        return *this;
    }
    OIParentRef& operator=(const OIParentRef& r) {
        // INFERRED: keep own colour bit, take other's pointer bits
        *pc = (*pc & 1u) | (*r.pc & 0xfffffffeu);
        return *this;
    }
};

struct OINode {
    unsigned int parentcolor;
    OINode* leftp;
    OINode* rightp;

    OIParentRef parent() { OIParentRef r; r.pc = &parentcolor; return r; }
    OINode*& left() { return leftp; }
    OINode*& right() { return rightp; }
};

extern "C" void fn_004c6770(OINode* x, unsigned int* rootpc)
{
    OIParentRef root;
    root.pc = rootpc;

    OINode* y = x->right();
    x->right() = y->left();
    if (y->left() != 0) {
        y->left()->parent() = x;
    }
    y->parent() = x->parent();
    if (x == root.pointer()) {
        root = y;
    } else if (x == x->parent().pointer()->left()) {
        x->parent().pointer()->left() = y;
    } else {
        x->parent().pointer()->right() = y;
    }
    y->left() = x;
    x->parent() = y;
}
