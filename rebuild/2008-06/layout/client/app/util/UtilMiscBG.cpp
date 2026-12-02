// =============================================================================
// UtilMiscBG.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/UtilMiscBG.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// 2008-06 native template instances of the util/ContentProvider.cpp unit in the application range 0055c000..00560000
// (inactive). Verified by tests/record_native_app_unit55c.py (receipt app-unit55c-working.json).
//
// All headers are read-only here. The unit includes the content-cache-inline variant of util/NativeContentProvider.h
// (ContentProvider owner), which declares RBX::operator<(const ContentId&, const ContentId&) inline: the original
// std::less<ContentId>::operator() 0055c000 and the map members that compare keys (_Lbound 0055ca90, find 0055e750,
// insert 0055eed0 / 0055ffc0, operator[] 00560720) call msvcp90 operator<(const string&, const string&) through the
// import directly, so the comparison is inline there; the out-of-line copy 0055bd50 is a one-jmp thunk to that import.
//
// Explicit instantiations only (no helper function that the binary does not contain):
//   * std::map<ContentId, ContentProvider::CachedContent> and its _Tree base (ContentProvider::contentCache, +0x178);
//   * the std::list<ContentRequest> (requestQueue, +0x138) and std::list<FailedUrl> (failedUrls, +0x154) members the
//     unit uses (ctor, push_back / push_front, erase, clear, dtor);
//   * std::vector<RequestCallback> (ContentRequest::callbacks);
//   * boost::shared_ptr<const std::string> from std::string* and its sp_counted_impl_p<std::string>;
//   * Name::declare<sContentProvider>() 0055ddb0 and NonFactoryProduct<Instance, sContentProvider>() 0055c080.
#include "content-cache-inline/util/NativeContentProvider.h"

namespace RBX
{
	template const Name& Name::declare<sContentProvider>();
	// 0055c080: Instance() 0055b7e0, then the ten NonFactoryProduct<Instance, sContentProvider> vtables
	// 0x82dba4 (+0x0) .. 0x82db28 (+0xc4), RTTI .?AV?$NonFactoryProduct@VInstance@RBX@@$1?sContentProvider@...
	template NonFactoryProduct<Instance, sContentProvider>::NonFactoryProduct();
}

template class std::map<RBX::ContentId, RBX::ContentProvider::CachedContent>;
template class std::_Tree<std::_Tmap_traits<RBX::ContentId, RBX::ContentProvider::CachedContent,
	std::less<RBX::ContentId>,
	std::allocator<std::pair<const RBX::ContentId, RBX::ContentProvider::CachedContent> >, false> >;

template std::list<RBX::ContentProvider::FailedUrl>::list();
template void std::list<RBX::ContentProvider::FailedUrl>::push_front(const RBX::ContentProvider::FailedUrl&);
template std::list<RBX::ContentProvider::FailedUrl>::iterator std::list<RBX::ContentProvider::FailedUrl>::erase(
	std::list<RBX::ContentProvider::FailedUrl>::const_iterator, std::list<RBX::ContentProvider::FailedUrl>::const_iterator);
template void std::list<RBX::ContentProvider::FailedUrl>::clear();
template std::list<RBX::ContentProvider::FailedUrl>::~list();

template std::list<RBX::ContentRequest>::list();
template void std::list<RBX::ContentRequest>::push_back(const RBX::ContentRequest&);
template std::list<RBX::ContentRequest>::iterator std::list<RBX::ContentRequest>::erase(
	std::list<RBX::ContentRequest>::const_iterator);
template void std::list<RBX::ContentRequest>::clear();
template std::list<RBX::ContentRequest>::~list();

template class std::vector<RBX::RequestCallback>;

template class boost::detail::sp_counted_impl_p<std::string>;
template boost::shared_ptr<const std::string>::shared_ptr(std::string*);
template void boost::shared_ptr<const std::string>::reset(std::string*);

// INFERRED: the callee is called with four pushed stack args and the caller pops (add esp,0x10),
// so it is declared __cdecl here even though it was listed as a thiscall-style helper.
extern "C" int __cdecl fn_004ca360(int a1, int a2, int a3, int a4);

// INFERRED: unknown global (likely a vtable or static table) whose address is stored into *b.
extern "C" char g_0093cd10[];

// INFERRED: the target name is unknown, so it uses the fn_<address> convention.
extern "C" void __cdecl fn_004cb170(int a, int b, int c)
{
    if (c != 3)
    {
        char zero = 0;
        fn_004ca360(a, b, c, *(int*)&zero);
        return;
    }
    *(int*)b = (int)g_0093cd10;
}
