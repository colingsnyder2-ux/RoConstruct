// native-flags: /O2 /GS- /EHsc /MD /I{headers}/../../../tools/rbxgs/Client/App /I{headers}/../../../tools/rbxgs/Client/App
// STOPGAP local-class-name server-exact unit copy of tools/rbxgs/Client/App/roc_espeon_vectorprocessrange009998d621c1fa19.cpp for 005abf90
#include <vector>
struct Item {unsigned char data[8];};
extern int processItem(Item*,void*);
int processRange(std::vector<Item>*container,void*argument){int result=0;for(std::vector<Item>::iterator current=container->begin(),end=container->end();current!=end;++current)result+=processItem(&*current,argument);return result;}
