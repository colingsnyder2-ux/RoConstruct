// =============================================================================
// AutoRecover_00565bc0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00565bc0.cpp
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

// INFERRED: no class headers were provided. The target is a compiler-generated
// adjustor thunk (sub ecx,16 / jmp to the real vector deleting destructor).
// The layout below is a stand-in: a 16-byte primary base plus a polymorphic
// secondary base at offset 16, which produces the adjustor{16} thunk.
namespace RBX
{

    class VDebugSettings;

    // INFERRED: stand-in for the primary base chain (vptr + 12 bytes of data = 16 bytes).
    struct DebugSettingsPrimaryBase {
        int pad[3];
        virtual ~DebugSettingsPrimaryBase() {}
    };

    // INFERRED: secondary base located at offset 16 (unit name hints GlobalSettingsItem<VDebugSettings>).
    template<class T>
    struct GlobalSettingsItem {
        virtual ~GlobalSettingsItem() {}
    };

    class DebugSettings : public DebugSettingsPrimaryBase, public GlobalSettingsItem<VDebugSettings> {
    public:
        DebugSettings() {}
        virtual ~DebugSettings() {}
    };

    // Forces instantiation of the vftable and the compiler-generated
    // deleting destructors and adjustor thunks.
    DebugSettings* CreateDebugSettings_forceEmit()
    {
        return new DebugSettings();
    }
}
