// from server: 77% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
#include <new>
struct String { String() { d[0] = 0; } __declspec(dllimport) String(const String&); __declspec(dllimport) ~String(); int d[7]; };
struct S {
    int vt; int f4; void* fn; int adj;
    String* f(String* out, void* obj);
};
String* S::f(String* out, void* obj)
{
    String tmp;
    int x = obj ? (int)((char*)obj - 0x1c) : 0;
    const String* r = ((const String* (__thiscall*)(int, String*))fn)(adj + x, &tmp);
    new (out) String(*r);
    return out;
}


