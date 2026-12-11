// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
#include <string>
struct X { char pad[0x58]; ~X(); };
struct Y { char pad[0x10]; ~Y(); };
struct D {
    char pad[0xc];
    std::string a;
    Y y;
    X x;
    std::string b;
    ~D();
};
D::~D() {}