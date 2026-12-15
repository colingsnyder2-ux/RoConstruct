// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// INFERRED: 005618e0 = boost::function<void(RequestResult, std::istream&)> converting ctor (functor by value, int tag)
// from the bind_t built in RBX::ContentProvider::load 00562f70 (call at 00563002); 005616e0 is its inlined assign_to.
// Evidence: 562f70 passes bind(parseContent 00561530, _1, _2, callback) in a 0x28-byte temp, ecx = 0x20-byte function.
#include "util/NativeContentProvider.h"
#include <boost/function.hpp>
#include <boost/bind.hpp>
#include <istream>

typedef boost::function<void(int, boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance> > >)> LoadCallback;
void parseContent(int, std::istream&, boost::function<void(int, boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance> > >)>); // 00561530, INFERRED istream&

typedef boost::function<void(RBX::RequestResult, std::istream&)> ReqFn;
void emit5618e0(LoadCallback cb, ReqFn* a, ReqFn* b)
{
	new (a) ReqFn(boost::bind(parseContent, _1, _2, cb), 0);
	new (b) ReqFn(boost::bind(parseContent, _1, _2, cb), 0);
}
