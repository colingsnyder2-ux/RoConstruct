// =============================================================================
// AppUnit48C_2008Signals.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8tree/AppUnit48C_2008Signals.cpp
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

#include "reflection/signal.h"
#include "v8tree/Instance.h"
#include <boost/any.hpp>
#include <boost/function.hpp>
#include <string>

template class RBX::Reflection::SignalDescImpl<1, void(float)>;
template class RBX::Reflection::SignalDescImpl<2, void(std::string, boost::shared_ptr<RBX::Instance>)>;
template class RBX::Reflection::TSignalDesc<void(float)>;
template class RBX::Reflection::TSignalDesc<void(std::string, boost::shared_ptr<RBX::Instance>)>;

template class boost::any::holder<boost::shared_ptr<RBX::Instance> >;
template boost::any& boost::any::operator=<boost::shared_ptr<RBX::Instance> >(const boost::shared_ptr<RBX::Instance>&);

// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
template class boost::function1<void,float,std::allocator<void> >;
template class boost::function2<void,std::basic_string<char,std::char_traits<char>,std::allocator<char> >,boost::shared_ptr<RBX::Instance>,std::allocator<void> >;
template class boost::function<void __cdecl(float),std::allocator<void> >;
template class boost::function<void __cdecl(std::basic_string<char,std::char_traits<char>,std::allocator<char> >,boost::shared_ptr<RBX::Instance>),std::allocator<void> >;
template class boost::signal1<void,float,boost::last_value<void>,int,std::less<int>,boost::function<void __cdecl(float),std::allocator<void> > >;
template class boost::signal2<void,std::basic_string<char,std::char_traits<char>,std::allocator<char> >,boost::shared_ptr<RBX::Instance>,boost::last_value<void>,int,std::less<int>,boost::function<void __cdecl(std::basic_string<char,std::char_traits<char>,std::allocator<char> >,boost::shared_ptr<RBX::Instance>),std::allocator<void> > >;
