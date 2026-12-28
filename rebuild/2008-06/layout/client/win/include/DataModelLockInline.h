// DataModelLockInline.h
// Shared declarations of DataModelLockInline.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include "v8datamodel/DataModel.h"
// inline copy of DataModelLock.cpp; the out-of-line copies come from Fn_0043f1c0.obj (identical code); inline keeps the TU codegen while ctor(shared_ptr) folds away

namespace RBX {
inline DataModel::Lock::Lock(const DataModel* dataModel) : lock(0) { doLock(dataModel); }
inline DataModel::Lock::Lock(boost::shared_ptr<const DataModel> dataModel) : lock(0) { doLock(dataModel.get()); }
inline void DataModel::Lock::doLock(const DataModel* dataModel) {
    if (dataModel) {
        mutex = dataModel->mutex;
        lock = new boost::recursive_mutex::scoped_lock(*mutex);
    }
}
inline DataModel::Lock::~Lock() { delete lock; }
}

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class boost::shared_ptr<boost::recursive_mutex>;
