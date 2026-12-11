// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
struct Guard { Guard(void*, bool, bool); ~Guard(); char d[0x30]; };
struct __declspec(dllimport) SM { virtual void a0(); virtual void render(); };
struct N { char p1[0xc]; void* z; char p2[0x878 - 0x10]; N* y; };
 struct RSM2 : SM { char pad[0x4720 - 4]; N* x; void render(); };
void RSM2::render() { N* a = x; N* b = a->y; void* p = b->z; Guard g(p, true, true); SM::render(); }

