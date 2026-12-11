// from server: 88% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
struct N { int a; N *next; int b; int val; };
bool __stdcall chk(int);
struct S { int pad; N *p; int f(); };
int S::f(){ if (p == 0) return 0; if (!chk(15)) { N *n = p; return n->val; } N *m = p->next; return m->val; }
