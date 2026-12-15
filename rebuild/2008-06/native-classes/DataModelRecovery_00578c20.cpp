// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS
// 2008-06 00578c20 (128 B, ret 4): DataModel helper that hands the shared per-process G3D::Array<Vector4> + flags
// object (00577690, function-local static) to the local Players/Player by run mode (00574fe0: 0 = none, 1-2 = client
// player, 3-4 = server/standalone). All class and member names below are INFERRED from the call shapes only.
namespace RBX {
    // INFERRED: 0xe bytes of state: G3D::Array<Vector4> (+0, 0xc bytes) and two flag bytes (+0xc/+0xd).
    struct RenderArrayState {
        char array[0xc];
        bool flagA;
        bool flagB;
        void assignArray(const RenderArrayState* src);   // 00576f90 G3D::Array<Vector4>::operator=
    };
    struct Players { void applyRenderState(RenderArrayState* s); };   // 004995d0
    struct Player  { void applyRenderState(RenderArrayState* s); };   // 004930d0
    struct PlayersFinder { Players* findPlayers(); };                  // 004125d0 ServiceProvider::find<Players>
}
extern "C" int fn_00574fe0(void* self);                      // run mode 0..4
extern "C" RBX::Player* fn_0049ac80(void* self);             // local player (cdecl)
extern "C" RBX::RenderArrayState* fn_00577690();             // shared state static

struct Fn00578c20Self { void applyRenderState(RBX::RenderArrayState* arg); };

void Fn00578c20Self::applyRenderState(RBX::RenderArrayState* arg)
{
    switch (fn_00574fe0(this)) {
    case 3:
    case 4: {
        RBX::RenderArrayState* src = fn_00577690();
        arg->assignArray(src);
        arg->flagA = src->flagA;
        arg->flagB = src->flagB;
        break;
    }
    case 0:
        if (this) {
            RBX::Players* players = ((RBX::PlayersFinder*)this)->findPlayers();
            if (players)
                players->applyRenderState(arg);
        }
        break;
    case 1:
    case 2: {
        RBX::Player* player = fn_0049ac80(this);
        if (player)
            player->applyRenderState(arg);
        break;
    }
    }
}
