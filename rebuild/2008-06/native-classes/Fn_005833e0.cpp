// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS /fp:fast
// 005833e0 RBX::Verb::Verb(VerbContainer*, std::string) hand-written unit (R3 manual, body from Verb.cpp)
#include "v8tree/Verb.h"
#include "StandardVerbs.h"

RBX::Verb::Verb(VerbContainer* container, std::string name)
    : name(Name::declare(name.c_str(), -1)), container(container) {
    container->verbs[&this->name] = this;
}
