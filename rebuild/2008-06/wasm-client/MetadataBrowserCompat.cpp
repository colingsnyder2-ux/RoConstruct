// Browser-only narrow RBX::Reflection::Metadata closure.
//
// Recovered MetadataContainersLifetime.cpp carries the Member/Properties/
// Functions/Events ctor+dtor bodies but also pulls in MetadataReflection
// (`Metadata::Reflection::load`, `readChildren`, `MergeBinder`, every
// `*::classDescriptor`) and native-only sizeof self-checks, making it
// net-negative on the strict link. And MetadataReflectionLoad.cpp only fails on
// MSVC std internals. Only the currently-missing symbols are provided here.
//
// sX are `extern char sX[]` class-name arrays; ctors match the recovered
// Metadata.h shapes (MetadataContainersLifetime.cpp uses empty bodies;
// Class::Class stores explorerOrderIndex=-1, explorerImageIndex=0).
#include "reflection/Metadata.h"

namespace RBX
{
	namespace Reflection
	{
		namespace Metadata
		{
			char sClass[] = "Class";
			char sClasses[] = "Classes";
			char sMember[] = "Member";
			char sProperties[] = "Properties";
			char sFunctions[] = "Functions";
			char sEvents[] = "Events";

			Class::Class() : explorerOrderIndex(-1), explorerImageIndex(0) {}
			Classes::Classes() {}

			Member::Member() {}
			Properties::Properties() {}
			Functions::Functions() {}
			Events::Events() {}
		}
	}
}
