// DataModel::getContentProvider() (v8datamodel/DataModel.h). No out-of-line body exists in the 2008-06 image:
// 00579c10 calls ServiceProvider::create<ContentProvider> (0041eea0) directly, i.e. this accessor inlined.
#include "v8datamodel/DataModel.h"
#include "util/ContentProvider.h"

namespace RBX
{
	ContentProvider* DataModel::getContentProvider()
	{
		return ServiceProvider::create<ContentProvider>(this);
	}
}
