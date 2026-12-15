// Browser smoke entry for the recovered DataModel: create it through the real
// 2008 entry point, report the result, then release it. Linked only by
// datamodel_browser_smoke.py (sources.json "smoke_sources"), never by the strict
// link probe, so the link gate stays rooted at DataModel::createDataModel.
#include <cstdio>

#include "v8datamodel/DataModel.h"

int main()
{
	std::printf("DATAMODEL_SMOKE_START\n");
	boost::shared_ptr<RBX::DataModel> dataModel = RBX::DataModel::createDataModel(false);
	if (!dataModel)
	{
		std::printf("DATAMODEL_SMOKE_FAIL null\n");
		return 1;
	}

	std::printf("DATAMODEL_CREATE_PASS\n");
	dataModel.reset();
	std::printf("DATAMODEL_SMOKE_DONE\n");
	return 0;
}
