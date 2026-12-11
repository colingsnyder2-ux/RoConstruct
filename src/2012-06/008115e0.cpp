// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
extern unsigned char g_flag;
void trace1(int, const char*, ...);
void trace2(int, const char*, ...);
struct S { void base(const char*); void f(const char* n); };
void S::f(const char* n) {
    if (g_flag) {
        trace1(g_flag, "JointInstance %p named", this);
        if (g_flag) trace2(g_flag, "Name: %s", n);
    }
    base(n);
}

