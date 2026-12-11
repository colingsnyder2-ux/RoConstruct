// =============================================================================
// W1_Construct00491290.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/W1_Construct00491290.cpp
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

#pragma include_alias("reflection/object.h", "../roc_descriptor_receiver_class_header_268a149c290eb686.cpp")
#undef _RELEASEASSERT
#include "reflection/object.h"
#include <boost/algorithm/string.hpp>
#include <boost/cstdint.hpp>

namespace RakNet { class BitStream; }
namespace RBX { namespace Network {
template<class T> class DescriptorReceiver {
 std::vector<const T*> idToDesc;
 int idBits;
 void learnName(std::string s, int i);
public:
 void getValue(unsigned int id, const T*& value) const { value = idToDesc.at(id); }
 void learn(RakNet::BitStream& stream, bool exchangeChecksum, bool useRakString);
 unsigned int receive(RakNet::BitStream& stream, const T*& value, bool versionCheck) const;
 bool verifyChecksum(const T* value, boost::uint32_t remoteChecksum);
};
using namespace Reflection;
template<> void DescriptorReceiver<PropertyDescriptor>::learnName(std::string s, int i) {
 std::vector<std::string> words;
 boost::split(words,s,boost::is_any_of(":"));
 const Name& n = Name::lookup(words[0]);
 ClassDescriptor::ClassDescriptors::const_iterator iter = ClassDescriptor::all_begin();
 while(iter != ClassDescriptor::all_end()) {
  const ClassDescriptor* c = *iter;
  if(c->name == n) {
   const Name& propertyName = Name::lookup(words[1]);
   PropertyContainer::CollectionType::const_iterator desc = c->PropertyContainer::findDescriptor(propertyName);
   if(desc != c->PropertyContainer::descriptors_end()) { idToDesc[i] = *desc; return; }
   else break;
  }
  ++iter;
 }
 idToDesc[i] = NULL;
}
} }
