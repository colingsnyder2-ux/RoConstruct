// 0045eef0: explicit instantiation of the class the body at 0045eef0 stores the vftable of (RTTI identity, twin_lane.py, no model)
#include "stats/Stats.h"

template class RBX::Stats::TypedStatsItem<int>;

// 005a4050: explicit instantiation of the class the body at 005a4050 stores the vftable of (RTTI identity, twin_lane.py, no model)
template class RBX::Stats::TypedStatsItem<float>;

// 005a4190: explicit instantiation of the class the body at 005a4190 stores the vftable of (RTTI identity, twin_lane.py, no model)
template class RBX::Stats::TypedStatsItem<int>;

// 005bc860 ??0?$TypedStatsItem@I@Stats@RBX@@QAE@PBI@Z (registry name, 194 B): TypedStatsItem<unsigned int>(const unsigned*),
// the stats item SoundService creates through Creatable<Instance>::create<TypedStatsItem<unsigned>, const unsigned*>
// (AppUnit5B4SoundReflection.cpp). Same pattern and flags as TwinInst_004b5100.cpp (TypedStatsItem<bool>): the Boost
// 1.35 pod-vtable profile inlines assign_to down to has_empty_target. update() 005bc930 (34 B) is the instance's
// virtual update.
template class RBX::Stats::TypedStatsItem<unsigned int>;

// INFERRED: raw offset writes; class layout for this Stats::Item subclass is unknown.
extern "C" void __fastcall fn_0045ebe0(void* self, int unusedEdx);
extern "C" bool fn_0060a2f0(void* args);

struct LocalArgs {
    unsigned int a;
    unsigned int b;
};

static inline void setPtr(void* self, int off, unsigned int v) {
    *(unsigned int*)((char*)self + off) = v;
}

extern "C" void* __fastcall fn_0045ecc0(void* self, int unusedEdx, unsigned int arg) {
    fn_0045ebe0(self, 0);
    LocalArgs local;
    local.a = 0x5ec170;
    setPtr(self, 0x00, 0x81a08c);
    setPtr(self, 0x10, 0x81a07c);
    setPtr(self, 0x14, 0x81a074);
    setPtr(self, 0x20, 0x81a06c);
    setPtr(self, 0x24, 0x81a05c);
    setPtr(self, 0x44, 0x81a04c);
    setPtr(self, 0x64, 0x81a03c);
    setPtr(self, 0x84, 0x81a02c);
    setPtr(self, 0xa4, 0x81a01c);
    setPtr(self, 0xc4, 0x81a00c);
    local.b = arg;
    setPtr(self, 0x158, 0);
    if (!fn_0060a2f0(&local)) {
        unsigned int* dst = (unsigned int*)((char*)self + 0x160);
        if (dst) {
            dst[0] = local.a;
            dst[1] = local.b;
        }
        setPtr(self, 0x158, 0x819cdc);
        return self;
    }
    setPtr(self, 0x158, 0);
    return self;
}

#include <stdlib.h>

// INFERRED: func_0045eef0 is the RBX::Script ctor (object size 0x178), one stack arg.
extern "C" void* __fastcall fn_0045eef0(void* self, int unusedEdx, void* arg);
// INFERRED: func_0045c300 is boost::shared_ptr<Script>::shared_ptr<Script, Creatable<Instance>::Deleter>(p, d); the Deleter is an empty 4-byte value.
extern "C" void* __fastcall fn_0045c300(void* self, int unusedEdx, void* p, int deleter);

extern "C" void* fn_0045f0a0(void* out, void* arg)
{
    int deleter = 0;
    void* p = malloc(0x178);
    void* obj = 0;
    if (p)
        obj = fn_0045eef0(p, 0, arg);
    fn_0045c300(out, 0, obj, deleter);
    return out;
}

// INFERRED: std::map<SoundType, shared_ptr<SoundChannel>>::insert (unique-key _Tree::insert, MSVC 2008 layout)

struct TreeNode {
    TreeNode* left;
    TreeNode* parent;
    TreeNode* right;
    unsigned key;
    char pad[9];
    char color;
    char isNil;
};

struct TreeIter {
    int proxy;
    TreeNode* node;
};

struct InsertResult {
    int proxy;
    TreeNode* node;
    bool inserted;
};

struct SoundTree {
    int proxy;
    int pad[5];
    TreeNode* head;
};

extern "C" TreeIter* __fastcall fn_004ae370(SoundTree* self, int unusedEdx, TreeIter* where, bool addLeft, TreeNode* y, const unsigned* val);
extern "C" void fn_004abf40(TreeIter* it);

extern "C" InsertResult* __fastcall fn_004af270(SoundTree* self, int unusedEdx, InsertResult* out, const unsigned* val)
{
    TreeNode* y = self->head;
    TreeNode* x = y->parent;
    bool addLeft = true;
    while (!x->isNil) {
        y = x;
        addLeft = *val < x->key;
        x = addLeft ? x->left : x->right;
    }
    TreeIter where;
    where.proxy = self->proxy;
    where.node = y;
    if (addLeft) {
        if (y == self->head->left) {
            TreeIter* r = fn_004ae370(self, 0, &where, true, y, val);
            out->node = r->node;
            out->inserted = true;
            out->proxy = r->proxy;
            return out;
        }
        fn_004abf40(&where);
    }
    if (where.node->key < *val) {
        TreeIter* r = fn_004ae370(self, 0, &where, addLeft, y, val);
        out->node = r->node;
        out->inserted = true;
        out->proxy = r->proxy;
        return out;
    }
    out->node = where.node;
    out->inserted = false;
    out->proxy = where.proxy;
    return out;
}
