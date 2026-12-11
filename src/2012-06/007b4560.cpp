// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
struct S { int p0,p1; int (__thiscall *fn)(void*, int); int adj; int idx; int f(void* value, int* arg); };
int S::f(void* value, int* arg)
{
    char* obj = (char*)value;
    if (obj) obj -= 0x1c; else obj = 0;
    return fn(obj + (*(int*)(*(char**)(obj + 0x84) + idx) + adj) + 0x84, *arg);
}

