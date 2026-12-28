// CDataModelPropGrid.h
// Declares CDataModelPropGrid.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include "CSelectionPropGrid.h"
#include "ActiveDocView.h"

class CDataModelPropGrid : public CSelectionPropGrid, public ActiveDocView {
    DECLARE_DYNAMIC(CDataModelPropGrid)
public:
    CDataModelPropGrid();
    virtual void update(boost::shared_ptr<RBX::DataModel>, boost::shared_ptr<RBX::DataModel>);
};
