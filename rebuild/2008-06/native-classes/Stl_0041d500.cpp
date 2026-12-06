// explicit std instantiation (_Allocate of map<const PropertyDescriptor*, Value> node); byte-exact
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
#include "v8datamodel/HistoryRecord.h"
typedef std::_Tree_nod<std::_Tmap_traits<const RBX::Reflection::PropertyDescriptor*, RBX::Reflection::Value, std::less<const RBX::Reflection::PropertyDescriptor*>, std::allocator<std::pair<const RBX::Reflection::PropertyDescriptor* const, RBX::Reflection::Value> >, false> > TN;
struct Acc : TN { typedef TN::_Node N; }; // _Node is protected
typedef Acc::N N;
template N* std::_Allocate<N>(size_t, N*);
