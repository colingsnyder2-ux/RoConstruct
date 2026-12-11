// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
#include <string>
#include <memory>
struct Base { char pad[0x3c]; ~Base(); };
struct D : Base {
    std::auto_ptr<std::string> s;
    ~D();
};
D::~D() {}