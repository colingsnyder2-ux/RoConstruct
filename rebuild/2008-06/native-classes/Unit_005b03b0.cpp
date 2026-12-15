// native-flags: /O2 /GS- /EHsc /MD /I{headers}/../../../tools/libs/boost_1_35_0 /I{headers}/../../../tools/rbxgs/Client/App
// server-exact (byte-verified) unit copy of tools/libs/boost_1_35_0/roc_espeon_scriptdefaultbind1358c320093deaa2206.cpp for 005b03b0
#include <boost/function.hpp>
#include <boost/bind.hpp>
struct lua_State;
unsigned noArguments();void noResults();
struct ScriptContext{typedef boost::function1<unsigned,lua_State*> Push;typedef boost::function2<void,lua_State*,unsigned> Read;void execute(int,const char*,const char*,Push,Read);void execute(int,const char*,const char*);};
void ScriptContext::execute(int identity,const char* script,const char* name){execute(identity,script,name,boost::bind(&noArguments),boost::bind(&noResults));}
