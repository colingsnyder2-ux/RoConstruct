// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "reflection/Metadata.h"

namespace RBX
{
	namespace Reflection
	{
		namespace Metadata
		{
			char sClasses[] = "ReflectionMetadataClasses";
			char sItem[] = "ReflectionMetadataItem";
			char sClass[] = "ReflectionMetadataClass";
			char sMember[] = "ReflectionMetadataMember";
			char sProperties[] = "ReflectionMetadataProperties";
			char sFunctions[] = "ReflectionMetadataFunctions";
			char sEvents[] = "ReflectionMetadataEvents";
		}
	}
}

template void RBX::Name::callDoDeclare<RBX::Reflection::Metadata::sClass>();
template void RBX::Name::callDoDeclare<RBX::Reflection::Metadata::sItem>();
