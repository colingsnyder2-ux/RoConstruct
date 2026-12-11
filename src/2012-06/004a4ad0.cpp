// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD 
struct Obj { void update(); };
extern "C" __declspec(dllimport) long __stdcall PostMessageA(void*, unsigned, unsigned, long);
struct S {
  char pad[0x20]; void* hwnd; char pad2[0x35c]; Obj* obj;
  void f(int);
};
void S::f(int)
{
    if (obj) { obj->update(); return; }
    if (hwnd) PostMessageA(hwnd, 0x465, 0, 0);
}
