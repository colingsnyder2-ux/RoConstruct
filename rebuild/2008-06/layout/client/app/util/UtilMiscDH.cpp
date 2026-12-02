// =============================================================================
// UtilMiscDH.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/UtilMiscDH.cpp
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

// 005bc090 ??0?$BoundFuncDesc@VRunService@RBX@@$$A6AXXZ$0A@@Reflection@RBX@@QAE@P8RunService@2@AEXXZPBDW4Security@Functio: explicit template instantiation (generic_templates.py, class form, byte-proved standalone)
#include <map>
#include <set>
#include <list>
#include <vector>
#include <string>
#include <algorithm>
#include <functional>
#include <memory>
#include <boost/shared_ptr.hpp>
#include <boost/weak_ptr.hpp>
#include <boost/function.hpp>
#include <boost/bind.hpp>
#include <boost/any.hpp>
#include "reflection/reflection.h"
#include "util/RunStateOwner.h"
#include "reflection/function.h"
#include "util/Object.h"

template class RBX::Reflection::BoundFuncDesc<RBX::RunService,void __cdecl(void),0>;

// INFERRED: std::map<unsigned, T> hint insert (iterator insert(const_iterator where, const value_type& v)),
// compiled with checked iterators; node layout: left +0, parent +4, right +8, key +0xc, isnil +0x19.
// INFERRED: tree layout: proxy +0, head +0x18, size +0x1c.

struct TreeNode {
    TreeNode* left;
    TreeNode* parent;
    TreeNode* right;
    unsigned key;
    unsigned pad;
    unsigned pad2;
    char color;
    char isnil;
};

struct TreeIter {
    void* proxy;
    TreeNode* node;
};

struct Tree {
    void* proxy;
    unsigned pad[5];
    TreeNode* head;
    unsigned size;
};

extern "C" int __fastcall fn_004af270(void* self, int unusedEdx, int a1, int a2);
extern "C" void __fastcall fn_004ae370(Tree* self, int unusedEdx, TreeIter* ret, int addLeft, TreeNode* where, const unsigned* val);
extern "C" void __fastcall fn_004abf40(TreeIter* self);
extern "C" void __fastcall fn_005b7250(TreeIter* self);
extern "C" bool __fastcall fn_005ecca0(TreeIter* self, int unusedEdx, TreeIter* other);
extern "C" void __cdecl _invalid_parameter_noinfo();

extern "C" TreeIter* __fastcall fn_00592350(Tree* self, int unusedEdx, TreeIter* ret,
                                            void* whereProxy, TreeNode* whereNode, const unsigned* val)
{
    if (self->size == 0) {
        fn_004ae370(self, 0, ret, 1, self->head, val);
        return ret;
    }
    if (!whereProxy || whereProxy != self->proxy)
        _invalid_parameter_noinfo();

    if (whereNode == self->head->left) {
        if (*val < whereNode->key) {
            fn_004ae370(self, 0, ret, 1, whereNode, val);
            return ret;
        }
    } else {
        if (!whereProxy || whereProxy != self->proxy)
            _invalid_parameter_noinfo();
        if (whereNode == self->head) {
            TreeNode* last = self->head->right;
            if (last->key < *val) {
                fn_004ae370(self, 0, ret, 0, last, val);
                return ret;
            }
        } else if (*val < whereNode->key) {
            TreeIter prev = { whereProxy, whereNode };
            fn_004abf40(&prev);
            if (prev.node->key < *val) {
                if (prev.node->right->isnil)
                    fn_004ae370(self, 0, ret, 0, prev.node, val);
                else
                    fn_004ae370(self, 0, ret, 1, whereNode, val);
                return ret;
            }
        } else if (whereNode->key < *val) {
            TreeIter next = { whereProxy, whereNode };
            TreeIter endIt = { self->proxy, self->head };
            fn_005b7250(&next);
            if (fn_005ecca0(&next, 0, &endIt) || *val < next.node->key) {
                if (whereNode->right->isnil)
                    fn_004ae370(self, 0, ret, 0, whereNode, val);
                else
                    fn_004ae370(self, 0, ret, 1, next.node, val);
                return ret;
            }
        }
    }

    TreeIter tmp;
    TreeIter* r = (TreeIter*)(long)fn_004af270(self, 0, (int)&tmp, (int)val);
    ret->proxy = r->proxy;
    ret->node = r->node;
    return ret;
}
