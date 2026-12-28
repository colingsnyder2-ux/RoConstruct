// IReferenceBinder.h
// Declares IReferenceBinder.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include "v8xml/XmlElement.h"
#include "v8tree/Instance.h"
#include "reflection/reflection.h"

namespace RBX
{
	// Resolves the references between instances while an XML document is read.
	class IReferenceBinder
	{
	public:
		virtual void announceID(const XmlNameValuePair* valueID, Instance* target) = 0;
		virtual void announceIDREF(const XmlNameValuePair* valueIDREF, Reflection::DescribedBase* propertyOwner, const IIDREF* idref) = 0;
	protected:
		void assign(const IIDREF*, Reflection::DescribedBase*, const InstanceHandle&);
	};
}
