#include "v8datamodel/DataModel.h"
// dsx: winner copy of DataModelLock.cpp for Fn_0043f1c0: Lock(const DataModel*), doLock, ~Lock inline (COMDAT, fold with the
// dsn DataModelLockInline.h copies instead of LNK4006); Lock(shared_ptr) stays out-of-line here (other TUs call it, none emit it)

namespace RBX {
inline DataModel::Lock::Lock(const DataModel* dataModel) : lock(0) { doLock(dataModel); }
DataModel::Lock::Lock(boost::shared_ptr<const DataModel> dataModel) : lock(0) { doLock(dataModel.get()); }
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
