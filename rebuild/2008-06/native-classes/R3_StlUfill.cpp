// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// R3 std::vector instantiations (library COMDATs): _Ucopy<unsigned*> 00423c00, _Ufill<enum> 0056f880, _Ufill<pair<uint,uint>> 0065ac20.
#include <vector>
#include <utility>
struct CRenderSettings { enum AASamples { AA_Dummy }; };
template class std::vector<unsigned int>;
template class std::vector<CRenderSettings::AASamples>;
template class std::vector<std::pair<unsigned int, unsigned int> >;
