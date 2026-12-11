// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD
#pragma pack(push, 2)
struct E { int a; short b; };
#pragma pack(pop)
inline void* operator new(unsigned, void* p) { return p; }
struct It { E* p; It& operator++() { ++p; return *this; } E& operator*() const { return *p; } bool operator!=(const It& o) const { return p != o.p; } };
E* __cdecl f(It first, It last, E* dest)
{
    for (; first != last; ++first, ++dest)
        new (dest) E(*first);
    return dest;
}

