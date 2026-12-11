#include <string>
#include <stdlib.h>

// INFERRED: no class headers were available, so the minimal G3D types needed
// for this member are reconstructed here, with offsets taken from the disassembly.
namespace G3D {

class Texture;

namespace _internal {
    void _releaseInputGrab_();
    void _restoreInputGrab_();
}

// INFERRED: assertion handler function pointer at 0x0094278c
typedef bool (__cdecl *AssertHook)(const char* expr, const std::string& msg,
                                   const char* file, int line,
                                   bool& ignoreAlways, bool useGui);
namespace _internal { extern AssertHook _failureHook; } // 0x0094278c

class System {
public:
    static void free(void* p);
};

template <class T>
class ReferenceCountedPointer {
    T* m_p;
};

class TextureManager {
public:
    class TextureArgs {
    public:
        virtual unsigned int hashCode() const;
        std::string filename;   // +4
        int a;                  // +0x20
        int b;                  // +0x24
        int c;                  // +0x28
        int d;                  // +0x2c
        double e;               // +0x30
    };
};

template <class Key, class Value>
class Table {
public:
    struct Entry {
        Key key;
        Value value;
        ~Entry();   // out of line (0x45b640)
    };

    struct Node {
        unsigned int hashCode;
        Entry entry;
        Node* next;
    };

    unsigned int m_unk0;
    unsigned int _size;
    Node** bucket;
    unsigned int numBuckets;

    void remove(const Key& key);
};

#define G3D_ASSERTM_LOCAL(flag, cond, exprText, msgText, line, exitFlag) \
    if (!(flag) && !(cond)) { \
        _internal::_releaseInputGrab_(); \
        bool doExit = false; \
        if (_internal::_failureHook != 0) { \
            std::string m(msgText); \
            doExit = _internal::_failureHook(exprText, m, \
                "d:\\Roblox\\Releases\\2008.06.17\\Client\\Rendering\\g3d\\include\\G3D/Table.h", \
                line, flag, true); \
        } \
        if (doExit) { exit(-1); } \
        _internal::_restoreInputGrab_(); \
    }

template <class Key, class Value>
void Table<Key, Value>::remove(const Key& key)
{
    unsigned int code = key.hashCode();
    unsigned int b = code % numBuckets;

    Node* n = bucket[b];
    Node* previous = 0;

    static bool ignoreFlag1 = false;
    G3D_ASSERTM_LOCAL(ignoreFlag1, n != 0, "n != NULL",
                      "Tried to remove a key that was not in the table.", 0x215, 0);

    do {
        if (code == n->hashCode &&
            n->entry.key.a == key.a &&
            n->entry.key.b == key.b &&
            n->entry.key.c == key.c &&
            n->entry.key.filename == key.filename &&
            n->entry.key.d == key.d &&
            n->entry.key.e == key.e) {

            Node* next = n->next;
            if (previous == 0) {
                bucket[b] = next;
            } else {
                previous->next = next;
            }
            n->entry.~Entry();
            System::free(n);
            --_size;
            return;
        }
        previous = n;
        n = n->next;
    } while (n != 0);

    static bool ignoreFlag2 = false;
    G3D_ASSERTM_LOCAL(ignoreFlag2, false, "false",
                      "Tried to remove a key that was not in the table.", 0x22d, 0);
}

template void Table<TextureManager::TextureArgs,
                    ReferenceCountedPointer<Texture> >::remove(const TextureManager::TextureArgs&);

} // namespace G3D

namespace G3D { namespace _internal {
    // INFERRED: G3D assertion hook pointer at 0x94278c, cdecl, 6 stack dwords
    extern bool (*assertionHook)(const char* expression, const std::string& message,
                                 const char* filename, int lineNumber,
                                 bool& ignoreAlways, bool useGuiPrompt);
}}

extern "C" void fn_0050a940(void); // G3D::_internal::_releaseInputGrab_
extern "C" void fn_0050a9b0(void); // G3D::_internal::_restoreInputGrab_

// INFERRED: minimal GWindow layout; vtable slot 0x84/4 = requiresMainLoop, int at +8 = loop counter
struct GWindowLoop {
    virtual void slot00(); virtual void slot01(); virtual void slot02(); virtual void slot03();
    virtual void slot04(); virtual void slot05(); virtual void slot06(); virtual void slot07();
    virtual void slot08(); virtual void slot09(); virtual void slot10(); virtual void slot11();
    virtual void slot12(); virtual void slot13(); virtual void slot14(); virtual void slot15();
    virtual void slot16(); virtual void slot17(); virtual void slot18(); virtual void slot19();
    virtual void slot20(); virtual void slot21(); virtual void slot22(); virtual void slot23();
    virtual void slot24(); virtual void slot25(); virtual void slot26(); virtual void slot27();
    virtual void slot28(); virtual void slot29(); virtual void slot30(); virtual void slot31();
    virtual void slot32();
    virtual bool requiresMainLoop();
    int pad;
    int loopCount;
};

extern "C" void __fastcall fn_004896d0(GWindowLoop* self, int unusedEdx); // GWindow::executeLoopBody

extern "C" void __fastcall fn_0047fa00(GWindowLoop* self, int unusedEdx) {
    // debugAssertM(requiresMainLoop() == false, ...)
    {
        static bool ignoreAlways = false;
        if (!ignoreAlways && self->requiresMainLoop()) {
            fn_0050a940();
            bool doExit = false;
            if (G3D::_internal::assertionHook) {
                doExit = G3D::_internal::assertionHook(
                    "requiresMainLoop() == false",
                    std::string("This GWindow implementation failed to overwrite runMainLoop even though it requires a main loop."),
                    "d:\\Roblox\\Releases\\2008.06.17\\Client\\Rendering\\g3d\\include\\GLG3D/GWindow.h",
                    0x209, ignoreAlways, true);
            }
            if (doExit) {
                exit(-1);
            }
            fn_0050a9b0();
        }
    }
    while (self->loopCount > 0) {
        fn_004896d0(self, 0);
    }
}
