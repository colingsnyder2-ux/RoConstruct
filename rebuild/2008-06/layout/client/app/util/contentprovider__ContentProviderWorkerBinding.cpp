// =============================================================================
// contentprovider__ContentProviderWorkerBinding.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/util/contentprovider__ContentProviderWorkerBinding.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include <functional>
#include "util/NativeContentProvider.h"

namespace boost
{
template<> template<>
function0<RBX::worker_thread::work_result, std::allocator<boost::function_base> >::function0(ContentProviderBind target, int) throw()
    : function_base()
{
    this->assign_to(target);
}
}

typedef char CallbackAbi32[sizeof(RBX::RequestCallback)==32?1:-1];
typedef char Function0Abi32[sizeof(boost::function0<RBX::worker_thread::work_result>)==32?1:-1];
typedef char BindingAbi16[sizeof(ContentProviderBind)==16?1:-1];
typedef char FunctorOffset8[offsetof(boost::function_base,functor)==8?1:-1];

template class boost::_mfi::mf0<enum RBX::worker_thread::work_result,RBX::ContentProvider>;
