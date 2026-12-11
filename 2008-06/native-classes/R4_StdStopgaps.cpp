// native-flags: /Od /Ob0 /GS /EHsc /MD /D_AFXDLL /D_MBCS /DNDEBUG /D_DLL
// R4 STOPGAP: std template leaf instances (ICF names): _Allocate<int> 00546070, vector<40-byte Cluster>::size 00546400,
// _Tree::_Lbound for map<ptr,string> 0054eb30 and map<unsigned,unsigned> 0054f870. INFERRED: Cluster size 40 from idiv 0x28.
#include <memory>
#include <vector>
#include <map>
#include <string>
struct R4Cluster_00546400 { int a[10]; };
struct R4Mesh_0054eb30;
template class std::vector<R4Cluster_00546400>;
template class std::map<R4Mesh_0054eb30*, std::string>;
template class std::map<unsigned, unsigned>;
int* r4_use_00546070(size_t n) { return std::_Allocate(n, (int*)0); }
