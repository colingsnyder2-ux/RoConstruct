// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// 2008-06 DataModel::getRenderSettings(Settings&) 00578c20 (128 B). Real members instead of fn_ shims.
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
