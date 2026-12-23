// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8world/Primitive.h"
#include "v8world/Contact.h"
namespace RBX
{
	Contact* Primitive::getContact(int i)
	{
		return static_cast<Contact*>(contacts.edges[i]);
	}
}
