// from server: 84% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
extern void* vt0[]; extern void* vt1[]; extern void* vt2[]; extern void* vt3[];
struct X {
    void* f_0;
    void* f_4;
    char pad_8[16];
    void* f_18;
    void* f_1c;
    void base();
    void run();
};
void X::run() {
    f_0 = vt0;
    f_4 = vt1;
    f_18 = vt2;
    f_1c = vt3;
    base();
}
extern "C" int reg(void*);
extern char obj;
void func2() { reg(&obj); }