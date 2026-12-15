// native-flags: /O2 /GS- /EHsc /MD /I{headers}/../../../tools/openrbx/Client /I{headers}/../../../tools/rbxgs/Client/App
// STOPGAP local-class-name server-exact unit copy of tools/openrbx/Client/roc_espclaude_f07ad658386bfc8c.cpp for 004adec0
#include <map>
#include <string>
struct Stream{int x;};
struct Key;
extern Stream& __cdecl operator<<(Stream&,unsigned int);extern Stream& __cdecl operator<<(Stream&,const std::string&);
struct S{std::map<const Key*,unsigned int> values;std::string get(const Key*);void f(Stream&);};
void S::f(Stream&output){output<<(unsigned int)values.size();for(std::map<const Key*,unsigned int>::iterator it=values.begin();it!=values.end();++it){unsigned int v=(*it).second;output<<v;std::string text=get((*it).first);output<<text;}}
