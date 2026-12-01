// =============================================================================
// AutoRecover_004c6980.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_004c6980.cpp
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

// INFERRED: boost::multi_index::detail::ordered_index_node_impl::link with compressed parent/color word.
struct Local_004c6980_Node;

struct Local_004c6980_ParentRef {
    unsigned int* r;
    Local_004c6980_ParentRef(unsigned int* r_) : r(r_) {}
    operator Local_004c6980_Node*() const {
        return (Local_004c6980_Node*)(*r & ~1u);
    }
    Local_004c6980_ParentRef& operator=(Local_004c6980_Node* p) {
        *r = (unsigned int)p | (*r & 1u);
        return *this;
    }
};

struct Local_004c6980_Node {
    unsigned int parentcolor_;
    Local_004c6980_Node* left_;
    Local_004c6980_Node* right_;

    Local_004c6980_ParentRef parent() { return Local_004c6980_ParentRef(&parentcolor_); }
    Local_004c6980_Node*& left() { return left_; }
    Local_004c6980_Node*& right() { return right_; }
};

extern "C" void fn_004c6870(Local_004c6980_Node* x, Local_004c6980_ParentRef root);

extern "C" void fn_004c6980(Local_004c6980_Node* x, int side, Local_004c6980_Node* position, Local_004c6980_Node* header)
{
    if (side == 0) {
        position->left() = x;
        if (position == header) {
            header->parent() = x;
            header->right() = x;
        } else if (position == header->left()) {
            header->left() = x;
        }
    } else {
        position->right() = x;
        if (position == header->right()) {
            header->right() = x;
        }
    }
    x->parent() = position;
    x->left() = 0;
    x->right() = 0;
    fn_004c6870(x, header->parent());
}
