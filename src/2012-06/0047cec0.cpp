// from server: 94% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
struct It { void* a; char* p; It& operator--() { --p; return *this; } It operator-(int n) const { It r(*this); --r.p; return r; } char& operator*() const { return *p; } };
struct __declspec(dllimport) S { char d[0x1c]; It end(); void push(char); };
struct __declspec(dllimport) S2 { char d[0x1c]; It end(); };
struct T : S { void f(); };
void T::f()
{
    It i = end() - 1;
    if (*i == ':') return;
    It j = ((S2*)this)->end() - 1;
    if (*j != '/') push('/');
}

