#include "RenderLib/ViewBase2008.h"

namespace RBX
{
ViewBase::ViewBase(boost::shared_ptr<DataModel> dataModel)
		: dataModel(dataModel),
		  lightingValid(false)
	{
	}

ViewBase::~ViewBase()
	{
	}

}
