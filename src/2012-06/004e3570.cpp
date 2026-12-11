// from server: 100% by Xemicl
// roc-lang: cpp
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD /D_SECURE_SCL=0
#include <string>
#include <vector>
struct E {
    std::string name;
    int data[10];
};
template class std::vector<E>;