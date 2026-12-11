// =============================================================================
// DataModel.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/DataModel.cpp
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

// INFERRED: class/struct layouts from the disassembly only (no header); Settings = Array (+0) + two bytes at +0xc/+0xd.
struct Array { Array& operator=(const Array&); }; // 00576f90 (G3D::Array<Vector4>::operator=)
struct Settings { char arr[0xc]; char a; char b; Array& array() { return *(Array*)arr; } };
struct Player { void apply(Settings&); };   // 004930d0
struct Players { void apply(Settings&); };  // 004995d0
struct DataModel {
    Players* findPlayers();                 // 004125d0 ServiceProvider::find<Players>
    void getRenderSettings(Settings& out);
};
int __cdecl getMode(DataModel*);            // 00574fe0
Settings* __cdecl getDefaults();            // 00577690
Player* __cdecl findLocalPlayer(DataModel*);// 0049ac80

void DataModel::getRenderSettings(Settings& out)
{
    switch (getMode(this)) {
    case 3:
    case 4: {
        Settings* s = getDefaults();
        out.array() = s->array();
        out.a = s->a;
        out.b = s->b;
        break;
    }
    case 0:
        if (this) {
            Players* p = findPlayers();
            if (p) p->apply(out);
        }
        break;
    case 1:
    case 2: {
        Player* p = findLocalPlayer(this);
        if (p) p->apply(out);
        break;
    }
    }
}
