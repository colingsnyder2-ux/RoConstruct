// INFERRED: the original defines a static SignalDesc in RunStateOwner.cpp.
// A header for this template is not available, so a minimal local declaration is used.
// Its constructor is emitted at 0x556960 and the destructor at 0x7fc810 (the atexit handler).

namespace RBX {
class RunService;
namespace Reflection {
template<class C, class Sig>
class SignalDesc {
public:
    SignalDesc(const char* name, const char* arg0);
    ~SignalDesc();
};
}

// INFERRED: the object lives at 0x973b40 as a static of type SignalDesc<RunService, void(float)>
static Reflection::SignalDesc<RunService, void(float)> event_Heartbeat("Heartbeat", "interval");
}

// INFERRED: this is std::vector<float>::_Construct_n(size_type, const float&)
// (VC9 layout: _Myfirst/_Mylast/_Myend at +0xc/+0x10/+0x14).
struct FloatVecHolder {
    int pad[3];
    float* first;
    float* last;
    float* end;
};

extern "C" void fn_004c6d40(void);                        // vector::_Xlen
extern "C" void* fn_00420b50(unsigned count, void* hint); // std::_Allocate<...>

// INFERRED: mirrors std::_Fill_n (scalar path of _Uninit_fill_n)
static inline void Fill_n(float* _First, unsigned _Count, const float& _Val)
{
    for (; 0 < _Count; --_Count, ++_First)
        *_First = _Val;
}

// INFERRED: mirrors vector::_Ufill
static inline float* Ufill(float* _Ptr, unsigned _Count, const float& _Val)
{
    Fill_n(_Ptr, _Count, _Val);
    return _Ptr + _Count;
}

// INFERRED: mirrors vector::_Buy
static inline bool Buy(FloatVecHolder* self, unsigned _Capacity)
{
    self->first = 0;
    self->last = 0;
    self->end = 0;
    if (_Capacity == 0)
        return false;
    if (0x3fffffff < _Capacity)
        fn_004c6d40();
    self->first = (float*)fn_00420b50(_Capacity, 0);
    self->last = self->first;
    self->end = self->first + _Capacity;
    return true;
}

extern "C" void __fastcall fn_006790b0(FloatVecHolder* self, int unusedEdx, unsigned _Count, const float& _Val)
{
    if (Buy(self, _Count))
        self->last = Ufill(self->first, _Count, _Val);
}

#include <stdlib.h>

extern "C" __declspec(dllimport) void __cdecl _invalid_parameter_noinfo(void);

struct T;
typedef T* E;

extern "C" int __fastcall fn_004c7a90(void* self, int unusedEdx, int a1, int a2, int a3, int a4);

// INFERRED: layout of the checked std::vector<T*> (secure-SCL iterators hold container ptr + element ptr)
struct VecLayout {
    VecLayout* cont;   // +0x00 : container proxy / self reference used by checked iterators
    int pad[2];        // +0x04
    E* first;          // +0x0c
    E* last;           // +0x10
};

struct IterLayout {
    VecLayout* cont;
    E* ptr;
};

// INFERRED: std::vector<T*>::insert(const_iterator where, const value_type& val)
// returning an 8-byte checked iterator through a hidden return pointer; the
// inner insert(where, 1, val) (_Insert_n) is the out-of-line fn_004c7a90.
extern "C" IterLayout* __fastcall fn_00679120(VecLayout* self, int unusedEdx,
                                              IterLayout* ret,
                                              VecLayout* whereCont,
                                              E* wherePtr,
                                              const E* val)
{
    E* first = self->first;
    E* last = self->last;
    int off;
    if ((((char*)last - (char*)first) & 0xfffffffc) == 0) {
        off = 0;
    } else {
        if (first > last)
            _invalid_parameter_noinfo();
        if (!whereCont || whereCont != self->cont)
            _invalid_parameter_noinfo();
        off = (int)((char*)wherePtr - (char*)first) >> 2;
    }

    fn_004c7a90(self, 0, (int)whereCont, (int)wherePtr, 1, (int)val);

    E* nfirst = self->first;
    if (nfirst > self->last)
        _invalid_parameter_noinfo();
    VecLayout* cont = self->cont;
    VecLayout* c = cont;
    if (!c)
        _invalid_parameter_noinfo();
    E* p = nfirst + off;
    if (p > c->last || p < (c ? c->first : ((VecLayout*)0)->first))
        _invalid_parameter_noinfo();

    ret->ptr = p;
    ret->cont = cont;
    return ret;
}

// INFERRED: this is an MSVC 2008 std::_Sort introsort loop on 4-byte elements.
// The disassembly pushes 3 args and pops them with add esp,0xc, so it is plain cdecl.

struct SortPair {
    int* first;
    int* second;
};

// _Unguarded_partition(pair* out, first, last)
extern "C" int fn_006789e0(SortPair* out, int* first, int* last);
// _Insertion_sort-like helper (first, last, 0)
extern "C" int fn_00678950(int* first, int* last, int zero);
// make_heap-like helper (first, last, 0, 0)
extern "C" int fn_00678910(int* first, int* last, int a3, int a4);
// sort_heap-like helper (first, last)
extern "C" int fn_00678d70(int* first, int* last);

extern "C" void fn_006791e0(int* first, int* last, int ideal)
{
    while ((last - first) > 32)
    {
        if (ideal <= 0)
        {
            if ((last - first) > 1)
                fn_00678910(first, last, 0, 0);
            fn_00678d70(first, last);
            return;
        }

        SortPair mid;
        fn_006789e0(&mid, first, last);

        ideal /= 2;
        ideal += ideal / 2;

        if ((mid.first - first) < (last - mid.second))
        {
            fn_006791e0(first, mid.first, ideal);
            first = mid.second;
        }
        else
        {
            fn_006791e0(mid.second, last, ideal);
            last = mid.first;
        }
    }

    if ((last - first) > 1)
        fn_00678950(first, last, 0);
}

#include <windows.h>
#include <objbase.h>

// INFERRED: globals at 0x97db4c (result) / 0x97db50 (initialized flag); GUIDs at 0x81e448 / 0x81e458.
extern void* g_cachedResult;
extern bool g_cachedInit;
extern const CLSID g_clsid;
extern const IID g_iid;

// INFERRED: COM interface, only vtable slots 0x48, 0x5c and Release(2) are used.
struct IUnknownLike {
    void** vtbl;
};

extern "C" void* fn_00678510()
{
    if (!g_cachedInit) {
        IUnknownLike* obj = 0;
        void* out = 0;
        CoInitialize(0);
        if (CoCreateInstance(g_clsid, 0, CLSCTX_INPROC_SERVER, g_iid, (void**)&obj) >= 0) {
            ((HRESULT (__stdcall*)(IUnknownLike*, int))obj->vtbl[0x48 / 4])(obj, 0);
            DWORD flags = 0x10004000;
            if (((HRESULT (__stdcall*)(IUnknownLike*, DWORD*, void**, void**))obj->vtbl[0x5c / 4])(obj, &flags, &g_cachedResult, &out) < 0) {
                g_cachedResult = 0;
                out = 0;
            }
            ((ULONG (__stdcall*)(IUnknownLike*))obj->vtbl[8 / 4])(obj);
        }
        CoUninitialize();
        g_cachedInit = true;
    }
    return g_cachedResult;
}

// INFERRED: std::__adjust_heap shape (sift down to leaf, then push-heap via fn_00678660)
extern "C" void fn_00678660(float* first, int hole, int top, float value);

extern "C" void fn_00678780(float* first, int hole, int len, float value)
{
    int top = hole;
    int child = 2 * hole + 2;
    while (child < len) {
        if (first[child - 1] > first[child])
            --child;
        first[hole] = first[child];
        hole = child;
        child = 2 * child + 2;
    }
    if (child == len) {
        first[hole] = first[len - 1];
        hole = len - 1;
    }
    fn_00678660(first, hole, top, value);
}

#include <string>

// INFERRED: red-black tree node layout of a std::map<std::string, T> (MSVC 2008 release).
struct MapNode {
    MapNode*    left;      // +0x00
    MapNode*    parent;    // +0x04
    MapNode*    right;     // +0x08
    std::string key;       // +0x0c
    char        pad[0x7d - 0x0c - sizeof(std::string)];
    char        isnil;     // +0x7d
};

// INFERRED: owner class holds the map's head node pointer at +0x18
struct MapOwner {
    char     pad[0x18];
    MapNode* head;
};

// lower_bound on a string-keyed map; returns head node if not found
extern "C" MapNode* __fastcall fn_00678830(MapOwner* self, int unusedEdx, const std::string& key)
{
    MapNode* result = self->head;
    MapNode* node = result->parent;
    while (!node->isnil) {
        if (node->key < key) {
            node = node->right;
        } else {
            result = node;
            node = node->left;
        }
    }
    return result;
}
