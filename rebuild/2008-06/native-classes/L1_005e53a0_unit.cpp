// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/../../../tools/rbxgs/Client/App
// STOPGAP: server-exact mined unit roc_espeon_transferlocalsbcf5270f5c28e1ee copied for 005e53a0 (inactive)
#include <vector>
struct Item;struct Destination{int reserved;std::vector<Item*>items;};struct Source{int reserved;std::vector<Item*>items;};struct Item{Destination*object;};
extern "C" void __cdecl detach(std::vector<Item*>*,Item**);
void __cdecl transfer(Source*source,Destination*destination){while(source->items.size()!=0){Item*item=*(source->items.end()-1);Destination*old=item->object;if(old){Item*owner=item;detach(&old->items,&owner);item->object=0;}if(destination){Item*value=item;destination->items.push_back(value);item->object=destination;}}}
