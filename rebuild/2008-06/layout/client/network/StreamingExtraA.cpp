// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "Network/IdSerializer.h"
#include "AppUnit49C_2008/Streaming2008.h"
#include "reflection/property.h"
#include <BitStream.h>
#include <boost/bind.hpp>
#include <algorithm>
#include <stdexcept>

namespace RBX
{
	namespace Network
	{

		void StringReceiver::receive(RakNet::BitStream& stream, std::string& value) // 004a6e20
		{
			unsigned char id;
			stream >> id; // 004a6380

			if (id == 0)
			{
				value.clear();
			}
			else if (id >> 7)
			{
				stream >> value; // 004a6610
				strings[id & 127] = value;
			}
			else
			{
				value = strings[id];
			}
		}

		void StringReceiver::receive(RakNet::BitStream& stream, const Name*& value) // 004a6f70
		{
			std::string s;
			receive(stream, s);

			value = &Name::declare(s.c_str(), -1); // 00553f90
		}

		// BLOCKED: both bodies call the static GuidItem<Instance> registry lookup 0049ba80 (cdecl, ret 0: returns true
		// with NULL for the null scope Name 00554270, else locks the registry mutex at singleton 009705e8 +0x20 and finds
		// the Guid::Data), which core util/GuidItem.h does not declare. Proposal: declare it there as
		// `static bool lookupByGuid(const Guid::Data& id, T*& item); // INFERRED: 0049ba80` (placeholder name, the
		// setGuid pattern); this guard's spelling of the call follows that proposal.

	}
}

// std::map derives from std::_Tree (VS2008 <xtree>); an explicit instantiation of the map does not instantiate the
// members of its base, so the trees are instantiated as well.
template class std::_Tree<
    std::_Tmap_traits<RBX::Guid::Data, std::vector<RBX::Network::IdSerializer::WaitItem>, std::less<RBX::Guid::Data>,
        std::allocator<std::pair<const RBX::Guid::Data, std::vector<RBX::Network::IdSerializer::WaitItem> > >, false> >;
template class std::_Tree<std::_Tmap_traits<std::string, unsigned char, std::less<std::string>,
    std::allocator<std::pair<const std::string, unsigned char> >, false> >;

template class std::vector<RBX::Network::IdSerializer::WaitItem>;
template class std::map<RBX::Guid::Data, std::vector<RBX::Network::IdSerializer::WaitItem> >;
template class std::map<std::string, unsigned char>;
template class std::_Container_base_aux_alloc_real<std::allocator<RBX::Network::IdSerializer::WaitItem> >;
template class std::_Container_base_aux_alloc_real<std::allocator<std::pair<RBX::Guid::Data const,
    std::vector<RBX::Network::IdSerializer::WaitItem, std::allocator<RBX::Network::IdSerializer::WaitItem> > > > >;
template class std::_Container_base_aux_alloc_real<std::allocator<
    std::pair<std::basic_string<char, std::char_traits<char>, std::allocator<char> > const, unsigned char> > >;
template class std::_Revranit<std::_Vector_const_iterator<RBX::Network::IdSerializer::WaitItem,
                                  std::allocator<RBX::Network::IdSerializer::WaitItem> >,
    std::iterator<std::random_access_iterator_tag, RBX::Network::IdSerializer::WaitItem, int,
        RBX::Network::IdSerializer::WaitItem const*, RBX::Network::IdSerializer::WaitItem const&> >;
template class std::_Revranit<
    std::_Vector_iterator<RBX::Network::IdSerializer::WaitItem, std::allocator<RBX::Network::IdSerializer::WaitItem> >,
    std::iterator<std::random_access_iterator_tag, RBX::Network::IdSerializer::WaitItem, int,
        RBX::Network::IdSerializer::WaitItem*, RBX::Network::IdSerializer::WaitItem&> >;
template class std::_Tmap_traits<RBX::Guid::Data,
    std::vector<RBX::Network::IdSerializer::WaitItem, std::allocator<RBX::Network::IdSerializer::WaitItem> >,
    std::less<RBX::Guid::Data>,
    std::allocator<std::pair<RBX::Guid::Data const,
        std::vector<RBX::Network::IdSerializer::WaitItem, std::allocator<RBX::Network::IdSerializer::WaitItem> > > >,
    0>;
template class std::_Vector_const_iterator<RBX::Network::IdSerializer::WaitItem,
    std::allocator<RBX::Network::IdSerializer::WaitItem> >;
template class std::_Vector_iterator<RBX::Network::IdSerializer::WaitItem,
    std::allocator<RBX::Network::IdSerializer::WaitItem> >;
template class std::allocator<std::_Tree_nod<std::_Tmap_traits<RBX::Guid::Data,
    std::vector<RBX::Network::IdSerializer::WaitItem, std::allocator<RBX::Network::IdSerializer::WaitItem> >,
    std::less<RBX::Guid::Data>,
    std::allocator<std::pair<RBX::Guid::Data const,
        std::vector<RBX::Network::IdSerializer::WaitItem, std::allocator<RBX::Network::IdSerializer::WaitItem> > > >,
    0> >::_Node*>;
template class std::allocator<
    std::_Tree_nod<std::_Tmap_traits<std::basic_string<char, std::char_traits<char>, std::allocator<char> >,
        unsigned char, std::less<std::basic_string<char, std::char_traits<char>, std::allocator<char> > >,
        std::allocator<
            std::pair<std::basic_string<char, std::char_traits<char>, std::allocator<char> > const, unsigned char> >,
        0> >::_Node*>;
template class std::allocator<std::pair<RBX::Guid::Data const,
    std::vector<RBX::Network::IdSerializer::WaitItem, std::allocator<RBX::Network::IdSerializer::WaitItem> > > >;
template class std::allocator<
    std::pair<std::basic_string<char, std::char_traits<char>, std::allocator<char> > const, unsigned char> >;
template class std::pair<
    std::_Tree<std::_Tmap_traits<RBX::Guid::Data,
        std::vector<RBX::Network::IdSerializer::WaitItem, std::allocator<RBX::Network::IdSerializer::WaitItem> >,
        std::less<RBX::Guid::Data>,
        std::allocator<std::pair<RBX::Guid::Data const, std::vector<RBX::Network::IdSerializer::WaitItem,
                                                            std::allocator<RBX::Network::IdSerializer::WaitItem> > > >,
        0> >::const_iterator,
    std::_Tree<std::_Tmap_traits<RBX::Guid::Data,
        std::vector<RBX::Network::IdSerializer::WaitItem, std::allocator<RBX::Network::IdSerializer::WaitItem> >,
        std::less<RBX::Guid::Data>,
        std::allocator<std::pair<RBX::Guid::Data const, std::vector<RBX::Network::IdSerializer::WaitItem,
                                                            std::allocator<RBX::Network::IdSerializer::WaitItem> > > >,
        0> >::const_iterator>;
template class std::pair<
    std::_Tree<std::_Tmap_traits<RBX::Guid::Data,
        std::vector<RBX::Network::IdSerializer::WaitItem, std::allocator<RBX::Network::IdSerializer::WaitItem> >,
        std::less<RBX::Guid::Data>,
        std::allocator<std::pair<RBX::Guid::Data const, std::vector<RBX::Network::IdSerializer::WaitItem,
                                                            std::allocator<RBX::Network::IdSerializer::WaitItem> > > >,
        0> >::iterator,
    std::_Tree<std::_Tmap_traits<RBX::Guid::Data,
        std::vector<RBX::Network::IdSerializer::WaitItem, std::allocator<RBX::Network::IdSerializer::WaitItem> >,
        std::less<RBX::Guid::Data>,
        std::allocator<std::pair<RBX::Guid::Data const, std::vector<RBX::Network::IdSerializer::WaitItem,
                                                            std::allocator<RBX::Network::IdSerializer::WaitItem> > > >,
        0> >::iterator>;
template class std::pair<
    std::_Tree<std::_Tmap_traits<std::basic_string<char, std::char_traits<char>, std::allocator<char> >, unsigned char,
        std::less<std::basic_string<char, std::char_traits<char>, std::allocator<char> > >,
        std::allocator<
            std::pair<std::basic_string<char, std::char_traits<char>, std::allocator<char> > const, unsigned char> >,
        0> >::const_iterator,
    std::_Tree<std::_Tmap_traits<std::basic_string<char, std::char_traits<char>, std::allocator<char> >, unsigned char,
        std::less<std::basic_string<char, std::char_traits<char>, std::allocator<char> > >,
        std::allocator<
            std::pair<std::basic_string<char, std::char_traits<char>, std::allocator<char> > const, unsigned char> >,
        0> >::const_iterator>;
template class std::pair<
    std::_Tree<std::_Tmap_traits<std::basic_string<char, std::char_traits<char>, std::allocator<char> >, unsigned char,
        std::less<std::basic_string<char, std::char_traits<char>, std::allocator<char> > >,
        std::allocator<
            std::pair<std::basic_string<char, std::char_traits<char>, std::allocator<char> > const, unsigned char> >,
        0> >::iterator,
    std::_Tree<std::_Tmap_traits<std::basic_string<char, std::char_traits<char>, std::allocator<char> >, unsigned char,
        std::less<std::basic_string<char, std::char_traits<char>, std::allocator<char> > >,
        std::allocator<
            std::pair<std::basic_string<char, std::char_traits<char>, std::allocator<char> > const, unsigned char> >,
        0> >::iterator>;
template class std::reverse_iterator<std::_Vector_const_iterator<RBX::Network::IdSerializer::WaitItem,
    std::allocator<RBX::Network::IdSerializer::WaitItem> > >;
template class std::reverse_iterator<std::_Vector_iterator<RBX::Network::IdSerializer::WaitItem,
    std::allocator<RBX::Network::IdSerializer::WaitItem> > >;
