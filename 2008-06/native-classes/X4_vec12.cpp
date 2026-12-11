// native-flags: /O2 /Ob2 /GS- /EHsc /MD /D_DLL
// STOPGAP X4 vector<12-byte> instantiations, tag X4
#include <vector>
struct V3 { float x, y, z; };
struct I3 { int a, b, c; };
struct C3 { float x, y, z; C3() : x(0), y(0), z(0) {} };
template class std::vector<V3>;
template class std::vector<I3>;
template class std::vector<C3>;
