// from server: 87% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
bool __cdecl g(bool, void*, int);
struct S { char pad[0x30]; int (__thiscall *fn)(void*, bool); int adj; int idx; char m3c; int f(void* value, bool b); };
int S::f(void* value, bool b)
{
    b = g(b, &m3c, 0);
    char* obj = (char*)value;
    if (obj) obj -= 0x1c; else obj = 0;
    int a = adj; int (__thiscall *p)(void*, bool) = fn; 
    int off = *(int*)(*(char**)(obj + 0x84) + idx);
    return p(obj + off + a + 0x84, b);
}
