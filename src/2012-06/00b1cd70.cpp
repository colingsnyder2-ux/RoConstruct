// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /MD
extern "C" void helper(void*);
struct Obj{void m(); char pad[0x3c]; void* a; void* b; void* c;}; extern Obj obj;
void func(){ helper(obj.c); helper(obj.b); helper(obj.a); obj.m();}