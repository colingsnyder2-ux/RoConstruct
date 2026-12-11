// from server: 100% by lenkuti
// roc-flags: /O2 /GS- /EHsc /MD
struct S{void f();}; typedef void(__thiscall* Fn)(void*,const char*); extern Fn assign;
void S::f(){assign((char*)this+2828,"");}
