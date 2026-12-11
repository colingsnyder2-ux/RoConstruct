// INFERRED: std::make_heap loop over 8-byte elements; callee is the adjust-heap helper, cdecl with 5 stack args (add esp,0x14).
struct HeapElem { int a; int b; };

extern "C" void fn_0067c780(HeapElem* first, int hole, int len, int a, int b);

extern "C" void fn_0067cae0(HeapElem* first, HeapElem* last)
{
    int len = (int)(last - first);
    int parent = len / 2;
    if (parent > 0) {
        do {
            --parent;
            fn_0067c780(first, parent, len, first[parent].a, first[parent].b);
        } while (parent > 0);
    }
}

// INFERRED: 8-byte element sorted by its float at offset 4 (ascending insertion sort,
// the std::sort small-range case). The first field is an opaque payload.
struct SortElem8 {
    int payload;
    float key;
};

extern "C" void fn_0067cb30(SortElem8* first, SortElem8* last)
{
    if (first == last)
        return;
    for (SortElem8* it = first + 1; it != last; ++it) {
        SortElem8 val = *it;
        if (val.key < first->key) {
            // shift the whole prefix up by one and put val at the front
            for (SortElem8* p = it; p != first; --p)
                *p = *(p - 1);
            *first = val;
        } else {
            // unguarded linear insert
            SortElem8* hole = it;
            while (val.key < (hole - 1)->key) {
                *hole = *(hole - 1);
                --hole;
            }
            *hole = val;
        }
    }
}

#include <algorithm>

// INFERRED: 8-byte element ordered by the float at +4 (fld dword [e+4]); the
// callee name says double*, but the compares are 32-bit float loads.
struct Elem {
    int a;
    float key;
};

struct ElemPair {
    Elem* first;
    Elem* second;
};

static inline bool lessE(const Elem& x, const Elem& y) { return x.key < y.key; }

extern "C" void fn_0067ca50(Elem* a, Elem* b, Elem* c); // ?$_Median@PAN@std@@YAXPAN00@Z

// std::_Unguarded_partition(first, last) with hidden pair return (cdecl).
extern "C" ElemPair fn_0067cc00(Elem* first, Elem* last)
{
    Elem* mid = first + (last - first) / 2;
    fn_0067ca50(first, mid, last - 1);

    Elem* pfirst = mid;
    Elem* plast = pfirst + 1;

    while (first < pfirst && !lessE(*(pfirst - 1), *mid) && !lessE(*mid, *(pfirst - 1)))
        --pfirst;
    while (plast < last && !lessE(*plast, *mid) && !lessE(*mid, *plast))
        ++plast;

    Elem* gfirst = plast;
    Elem* glast = pfirst;

    for (;;) {
        for (; gfirst < last; ++gfirst) {
            if (lessE(*mid, *gfirst))
                continue;
            if (lessE(*gfirst, *mid))
                break;
            std::iter_swap(plast, gfirst);
            ++plast;
        }
        for (; first < glast; --glast) {
            if (lessE(*(glast - 1), *mid))
                continue;
            if (lessE(*mid, *(glast - 1)))
                break;
            --pfirst;
            std::iter_swap(pfirst, glast - 1);
        }
        if (glast == first && gfirst == last) {
            ElemPair r = { pfirst, plast };
            return r;
        }
        if (glast == first) {
            if (plast != gfirst)
                std::iter_swap(pfirst, plast);
            ++plast;
            std::iter_swap(pfirst, gfirst);
            ++pfirst;
            ++gfirst;
        } else if (gfirst == last) {
            --glast;
            --pfirst;
            std::iter_swap(glast, pfirst);
            std::iter_swap(pfirst, --plast);
        } else {
            std::iter_swap(gfirst, --glast);
            ++gfirst;
        }
    }
}

// INFERRED: callee is vector<Listener<Players,SuperSafeChanged>*, alloc>::push_back
// (thiscall: ecx = vector, one stack arg = const T&). Declared per the fixed naming convention.
extern "C" void __fastcall fn_004213a0(void* vec, int unusedEdx, void* const* value);

// INFERRED: target is a thiscall member (uses ecx, ret 4). It pushes its argument onto
// the listener vector stored at this+0xD8.
extern "C" void __fastcall fn_0067da50(char* self, int unusedEdx, void* listener)
{
    void* local = listener;
    fn_004213a0(self + 0xd8, 0, &local);
}

#include <string>

// INFERRED: font layout from offsets only: char widths at +0, cell size at +0x200/+0x204
struct FontObj {
    int widths[128];
    int cellW;
    int cellH;
};

// INFERRED: arg meanings guessed from the disassembly
extern "C" void __fastcall fn_006843f0(FontObj* self, int unusedEdx,
    float* out, const std::string* text, double x, double y,
    double scaleW, double scaleH, int mono, float* quads)
{
    double sx = scaleW / self->cellW;
    double sy = scaleH / self->cellH;
    float v = (float)(self->widths[0x4D] * 0.5f * sy);
    unsigned n = (unsigned)text->size();
    for (unsigned i = 0; i < n; i++) {
        unsigned char c = (*text)[i] & 0x7f;
        if (c != 0x20) {
            int row = c >> 4;
            int col = c & 0xf;
            double xx = x;
            if (!mono)
                xx = x * (self->cellW - self->widths[c]) * sx;
            quads[0] = (float)(self->cellW * col);
            quads[1] = (float)(self->cellH * row + 1);
            quads[2] = (float)xx;
            quads[3] = (float)(xx + sx);
            quads[4] = (float)(self->cellW * (col + 1) - 1);
            quads[5] = (float)(self->cellH * (row + 1) - 2);
            quads[6] = v;
            quads += 16;
        }
        if (!mono)
            x += self->widths[c] * sx;
        else
            x += sx;
    }
    out[0] = (float)x;
    out[1] = (float)y;
}

// INFERRED: constants at 0x82d038 and 0x84e800 unknown; placeholders.
extern const double kScale;
extern const double kFixedScale;

// INFERRED: layout from offsets only; self+0 is a 128-entry int width table,
// 0x134 fixed width, 0x200 baseW, 0x204 baseH.
extern "C" void __fastcall fn_00684640(char* self, int unusedEdx, float* out,
                                       std::string* str, double scale, int fixedWidth)
{
    int baseW = *(int*)(self + 0x200);
    int baseH = *(int*)(self + 0x204);
    double s = scale * kScale;
    double ratio = (double)baseW / ((double)baseW * s / baseH);
    double total = 0.0;
    int n = (int)str->size();

    if (!fixedWidth) {
        for (int i = 0; i < n; ++i)
            total += (double)((int*)self)[(*str)[i] & 0x7f] * ratio;
        out[0] = (float)total;
        out[1] = (float)s;
    } else {
        int w = *(int*)(self + 0x134) * n;
        out[0] = (float)(ratio * (double)w * kFixedScale);
        out[1] = (float)s;
    }
}

#include "G3D/BinaryInput.h"

namespace G3D {
// INFERRED: not declared in the native headers; signature from mangled callee name
bool fileExists(const std::string& filename);
}

// INFERRED: ref-counted pointer return type (vtable 0x84d1d4, ptr, shared count)
struct RefPtrResult {
    void* ptr;
    int* count;
    virtual ~RefPtrResult() {}
};

extern "C" int fn_006a0920(int size);
extern "C" int __fastcall fn_00684b10(void* self, int unusedEdx, const std::string* name, G3D::BinaryInput* bi);

extern "C" RefPtrResult fn_00684eb0(const std::string& filename)
{
    RefPtrResult r;
    r.ptr = 0;
    r.count = 0;
    if (!G3D::fileExists(filename)) {
        return r;
    }
    G3D::BinaryInput bi(filename, G3D::G3D_LITTLE_ENDIAN, true);
    void* obj = (void*)fn_006a0920(0x218);
    void* res = 0;
    if (obj) {
        res = (void*)fn_00684b10(obj, 0, &filename, &bi);
    }
    r.ptr = res;
    int* c = (int*)fn_006a0920(4);
    if (c) {
        *c = 1;
    }
    r.count = c;
    return r;
}

struct TreeNode {
    TreeNode* left;
    TreeNode* parent;
    TreeNode* right;
    char color;
    char isnil;
};

extern "C" int __fastcall fn_0068fff0(void* self, int unusedEdx, int a1);

// INFERRED: std::_Tree::_Erase style recursive node destruction
extern "C" int __fastcall fn_0068fff0(void* self, int unusedEdx, int a1)
{
    TreeNode* node = (TreeNode*)a1;
    while (!node->isnil) {
        fn_0068fff0(self, 0, (int)node->right);
        TreeNode* next = node->left;
        ::operator delete(node);
        node = next;
    }
    return 0;
}

// INFERRED: std::map/set-style tree erase(first, last) with checked iterators {container, node}.
struct TreeIter {
    void* cont;
    int* node;
};

struct TreeSelf {
    void* proxy;
    char pad[0x14]; // INFERRED: unused here
    int* head;
    int size;
};

extern "C" int __fastcall fn_0068fff0(void* self, int unusedEdx, int a1);
extern "C" int __fastcall fn_0068d3e0(void* self, int unusedEdx);
extern "C" int __fastcall fn_00691f90(void* self, int unusedEdx, int a1, int a2, int a3);

extern "C" TreeIter* __fastcall fn_006939b0(TreeSelf* self, int unusedEdx, TreeIter* out,
                                            TreeIter first, TreeIter last)
{
    if ((int)first.node == self->head[0] && (int)last.node == (int)self->head) {
        fn_0068fff0(self, 0, self->head[1]);
        self->head[1] = (int)self->head;
        self->size = 0;
        self->head[0] = (int)self->head;
        self->head[2] = (int)self->head;
        out->cont = self->proxy;
        out->node = (int*)self->head[0];
        return out;
    }
    while (first.node != last.node) {
        int* cur = first.node;
        void* c = first.cont;
        fn_0068d3e0(&first, 0);
        TreeIter tmp;
        fn_00691f90(self, 0, (int)&tmp, (int)c, (int)cur);
    }
    out->cont = self->proxy;
    out->node = first.node;
    return out;
}
