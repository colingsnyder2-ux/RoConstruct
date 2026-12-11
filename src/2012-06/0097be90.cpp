// from server: 94% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
struct CS { int d[6]; };
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CS *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CS *);
struct S {
    int pad;
    int idx;
    CS cs;
    int pad2[1];
    int *b, *e;
    void f();
};
void S::f()
{
    CS *l = &cs;
    EnterCriticalSection(l);
    ++idx;
    int n = (int)(e - b); if (idx == n) idx = 0;
    LeaveCriticalSection(l);
}


