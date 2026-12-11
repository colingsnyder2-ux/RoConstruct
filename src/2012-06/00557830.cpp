// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
#include <string>
std::wstring g;
void h();
void f()
{
    g += L'7';
    g += L'N';
    h();
    g += L"q";
    g += L'X';
}
