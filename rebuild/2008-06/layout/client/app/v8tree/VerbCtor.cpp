// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8tree/Verb.h"
#include "StandardVerbs.h"

RBX::Verb::Verb(VerbContainer* container, std::string name)
    : name(Name::declare(name.c_str(), -1)),
      container(container)
{
	container->verbs[&this->name] = this;
}
