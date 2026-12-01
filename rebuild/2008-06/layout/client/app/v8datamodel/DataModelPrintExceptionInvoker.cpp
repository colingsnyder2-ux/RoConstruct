// =============================================================================
// datamodel__DataModelPrintExceptionInvoker.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/datamodel__DataModelPrintExceptionInvoker.cpp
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

#include "util/standardout.h"
#include <boost/bind.hpp>
#include <boost/function.hpp>

typedef boost::_bi::bind_t<
	void,
	void (__cdecl*)(const boost::function0<void>&, RBX::MessageType, bool),
	boost::_bi::list3<
		boost::_bi::value<boost::function0<void> >,
		boost::_bi::value<RBX::MessageType>,
		boost::_bi::value<bool> > > PrintExceptionBind;

template struct boost::detail::function::void_function_obj_invoker0<PrintExceptionBind, void>;
template struct boost::detail::function::functor_manager<PrintExceptionBind, std::allocator<boost::function_base> >;

// INFERRED: explicit instantiation of the SFINAE-constrained constructor is rejected by cl 15.00 (C2770), so it is
#pragma inline_depth(0)
void rbxMakePrintExceptionFn(boost::function0<void>* out, PrintExceptionBind b) { new (out) boost::function0<void>(b); }
template PrintExceptionBind boost::bind<void, const boost::function0<void>&, RBX::MessageType, bool, boost::function0<void>, RBX::MessageType, bool>(
	void (__cdecl*)(const boost::function0<void>&, RBX::MessageType, bool), boost::function0<void>, RBX::MessageType, bool);

typedef boost::_bi::bind_t<
	std::string,
	std::string (__cdecl*)(std::string, std::string),
	boost::_bi::list2<
		boost::_bi::value<std::string>,
		boost::_bi::value<std::string> > > StringPairBind;

template struct boost::detail::function::functor_manager<StringPairBind, std::allocator<boost::function_base> >;
void rbxMakeStringPairFn(boost::function0<std::string>* out, StringPairBind b) { new (out) boost::function0<std::string>(b); }
#pragma inline_depth()
