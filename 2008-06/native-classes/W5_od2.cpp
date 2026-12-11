// native-flags: /Od /Oy- /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// W5: 005411c0 std::_Vector_val<unsigned short>::~_Vector_val (/Od STL instance; ICF-shared with _Tmap_traits dtor spellings).
#include <vector>
void w5_use() { std::vector<unsigned short> v; v.push_back(1); }
