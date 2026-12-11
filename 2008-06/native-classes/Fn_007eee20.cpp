// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/std-noinline-string /I{headers}/boost-function-pod-vtable-memptr
// 007eee20 DHTMLWindow Resize descriptor dynamic initializer (hand-written; registry label desc_setPing is a stale name for the 0096cd28 static func_Resize, body from AppLeaves2008DHTMLWindow.cpp)
#include "AppLeaves2008/DHTMLWindow2008.h"
using namespace RBX;
static Reflection::BoundFuncDesc<DHTMLWindow, void(int, int), 2> func_Resize(&DHTMLWindow::resize, "Resize", "x", "y", Reflection::FunctionDescriptor::NeedTrustedCaller);
