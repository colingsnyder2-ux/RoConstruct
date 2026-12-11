// native-flags: /Od /Ob0 /GS /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// client/templates/machinery.cpp: std::set<int>/std::map<int,int> tree members (0054c2d0..00550a30), explicit instantiation.
#include <set>
#include <map>
template class std::set<int>;
template class std::map<int, int>;
std::pair<std::set<int>::iterator,bool> ins(std::set<int>& s,int v){ return s.insert(v); }
std::set<int>::iterator insh(std::set<int>& s,std::set<int>::iterator w,int v){ return s.insert(w,v); }
std::set<int>::iterator era(std::set<int>& s,std::set<int>::iterator w){ return s.erase(w); }
std::set<int>::iterator era2(std::set<int>& s,std::set<int>::iterator a,std::set<int>::iterator b){ return s.erase(a,b); }
std::set<int>::size_type era3(std::set<int>& s,int k){ return s.erase(k); }
int& mi(std::map<int,int>& m,int k){ return m[k]; }
std::map<int,int>::iterator minsh(std::map<int,int>& m,std::map<int,int>::iterator w,const std::pair<const int,int>& v){ return m.insert(w,v); }
