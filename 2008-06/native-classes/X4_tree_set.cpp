// native-flags: /Od /Ob0 /GS /EHsc /MD /D_DLL
// STOPGAP X4 std tree instantiations, tag X4
#include <set>
#include <map>
#include <string>
struct K; struct T;
template class std::set<int>;
template class std::set<K*>;
template class std::set<std::string>;
template class std::multiset<int>;
template class std::map<int,int>;
template class std::map<int,T*>;
template class std::map<K*,int>;
template class std::map<std::string,int>;
template class std::map<std::string,T*>;
template class std::multimap<int,int>;
