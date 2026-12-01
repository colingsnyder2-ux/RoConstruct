// INFERRED: 8-byte element {payload, float sort key at +4}; 3-element sorting network, cdecl.
struct KeyedPair {
    int value;
    float key;
};

static inline void swapPair(KeyedPair* a, KeyedPair* b)
{
    if (a != b) {
        KeyedPair t = *a;
        *a = *b;
        *b = t;
    }
}

extern "C" void fn_0067c800(KeyedPair* a, KeyedPair* b, KeyedPair* c)
{
    if (a->key > b->key)
        swapPair(b, a);
    if (b->key > c->key)
        swapPair(c, b);
    if (a->key > b->key)
        swapPair(b, a);
}

// INFERRED: 8-byte POD element, copy-constructed via placement new in a fill_n loop
struct Elem8 {
    unsigned int a;
    unsigned int b;
};

extern "C" void fn_0067ca20(Elem8* dest, unsigned int count, const Elem8* value)
{
    if (count > 0) {
        do {
            if (dest) {
                dest->a = value->a;
                dest->b = value->b;
            }
            --count;
            ++dest;
        } while (count > 0);
    }
}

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

// INFERRED: minimal local types, no authentic headers; best-effort draft, not compiled or diffed.
#include <stdio.h>
#include <exception>

extern "C" int fn_006a0920(int a1);

#include <G3D/BinaryInput.h>   // real G3D 6.09 class: readUInt16 is inline there (no separate function in the exe)

struct FontTexture {
    unsigned int widths[128];   // 0x000
    int cellsX;                 // 0x200
    int cellsY;                 // 0x204
    unsigned int val;           // 0x208
    char texturePtr[8];         // 0x20c Ogre::TexturePtr
    void* pixelBuffer;          // 0x210
};

extern "C" unsigned int __fastcall fn_00509b40(G3D::BinaryInput* self, int unusedEdx);
extern "C" FontTexture* __fastcall fn_00684b10(FontTexture* self, int unusedEdx, void* arg1, G3D::BinaryInput* in)
{
    // INFERRED: body not recoverable without Ogre headers; reads and layout only
    fn_00509b40(in, 0);
    for (int i = 0; i < 128; ++i)
        self->widths[i] = in->readUInt16();
    self->val = in->readUInt16();
    int n = in->readUInt16() / 16;
    self->cellsX = n;
    self->cellsY = n;
    return self;
}
