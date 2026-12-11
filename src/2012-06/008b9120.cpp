// from server: 100% by Xemicl
// roc-cl: 50727
// roc-flags: /O2 /Ob1 /GS- /MT
struct Str { char d[0x20]; void init(const Str &); };
struct T { Str s; int x; int pad; };
void f(T *first, T *last, const T &v)
{
    for (; first != last; ++first) {
        first->s.init(v.s);
        first->x = v.x;
    }
}
