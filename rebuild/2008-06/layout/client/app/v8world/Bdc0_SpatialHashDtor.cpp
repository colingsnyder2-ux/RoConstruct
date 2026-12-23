// =============================================================================
// Bdc0_SpatialHashDtor.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8world/Bdc0_SpatialHashDtor.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: global 009625a8 is RBX::spatialHashLevels in NativeGlobalData2008.cpp (unit called it numSpatialLevels).
#include <vector>
#include <utility>
#include <cstring>
#include <G3D/Array.h>

namespace RBX
{

	class World;
	class ContactManager;
	class Primitive;

	struct ContactNode {
		void* data;
		ContactNode* next;              // 0x04
	};

	struct SpatialNode {
		unsigned short children[8];
		unsigned short level;
		unsigned char flag;
		Primitive* primitive;
		int index;
		int grid[3];
		SpatialNode* next;              // 0x28
	};

	typedef std::pair<ContactNode*, SpatialNode*> SpatialBucket;

	extern int spatialHashLevels;

	class SpatialHash {
	public:
		int field0;
		World* world;
		ContactManager* contactManager;
		std::vector<SpatialBucket> levels[4];   // 0x0c
		ContactNode* extraContacts;             // 0x6c
		ContactNode* extraContacts2;            // 0x70
		SpatialNode* extraNodes;                // 0x74
		int nodesOut;                           // 0x78
		int maxBucket;                          // 0x7c
		G3D::Array<Primitive*> found;           // 0x80

		SpatialHash(World* world, ContactManager* contactManager);
		~SpatialHash();
	};

	SpatialHash::~SpatialHash()
	{
		for (int level = 0; level < spatialHashLevels; level++) {
			if (levels[level].size() != 0) {
				for (unsigned int i = 0; i < (unsigned int) (0x10000 >> level); i++) {
					unsigned int j = i;
					if (levels[level][i].first != NULL) {
						while (levels[level][i].first != NULL) {
							ContactNode* temp = levels[level][i].first;

							levels[level][i].first = levels[level][j].first->next;

							delete temp;

							nodesOut--;
						}
					}

					unsigned int k = i;
					if (levels[level][i].second != NULL) {
						{ bool more = true;
							while (more && levels[level][i].second != NULL) {
								SpatialNode* temp = levels[level][i].second;

								levels[level][i].second = levels[level][k].second->next;

								delete temp;
							}
						}
					}
				}
			}
		}

		while (extraContacts != NULL) {
			ContactNode* temp = extraContacts;

			extraContacts = temp->next;

			delete temp;
		}

		while (extraContacts2 != NULL) {
			ContactNode* temp = extraContacts2;

			extraContacts2 = temp->next;

			delete temp;
		}

		while (extraNodes != NULL) {
			SpatialNode* temp = extraNodes;

			extraNodes = temp->next;

			delete temp;
		}
	}

}
