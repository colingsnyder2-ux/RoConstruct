// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS
// INFERRED: vendor DataModel destructor; real boost/shared_ptr members and std::string
// give the compiler-generated release sequence and EH state writes.
#include <string>
#include <boost/shared_ptr.hpp>

extern "C" char g_008303cc[];
extern "C" char g_008303c0[];
extern "C" char g_008303b8[];
extern "C" char g_008303b0[];
extern "C" char g_008303a0[];
extern "C" char g_00830390[];
extern "C" char g_00830380[];
extern "C" char g_00830370[];
extern "C" char g_00830360[];
extern "C" char g_00830350[];
extern "C" char g_00830340[];
extern "C" char g_00830330[];
extern "C" char g_00830320[];
extern "C" char g_00830318[];
extern "C" char g_0083030c[];
extern "C" char g_00830304[];
extern "C" char g_008302f8[];

struct Local_Notifier_0057ad70 { void removeListener(void* listener) const; };

struct Local_ServiceProviderBase_0057ad70 { char pad[0x1c8]; ~Local_ServiceProviderBase_0057ad70(); };
struct Local_VerbContainerBase_0057ad70 { char pad[8]; ~Local_VerbContainerBase_0057ad70(); };
struct Local_OtherBases_0057ad70 { char pad[0x30]; ~Local_OtherBases_0057ad70() {} };

struct T0; struct T1; struct T2; struct T3; struct T4; struct T5; struct M;

struct Local_DataModel_0057ad70 :
    Local_ServiceProviderBase_0057ad70, Local_VerbContainerBase_0057ad70, Local_OtherBases_0057ad70
{
    boost::shared_ptr<T0> p0;   // 0x200
    boost::shared_ptr<T1> p1;   // 0x208
    boost::shared_ptr<T2> p2;   // 0x210
    boost::shared_ptr<T3> p3;   // 0x218
    boost::shared_ptr<T4> p4;   // 0x220
    boost::shared_ptr<T5> p5;   // 0x228
    int field230;               // 0x230
    std::string uiMessage;      // 0x234
    int drawId;                 // 0x250
    void* tempMetric;           // 0x254
    bool dirty;                 // 0x258
    bool renderEnabled;         // 0x259
    char pad259[7];             // -> 0x260
    boost::shared_ptr<M> mutex; // 0x260

    __forceinline ~Local_DataModel_0057ad70()
    {
        char* p = (char*)this;
        *(void**)(p + 0x000) = g_008303cc;
        *(void**)(p + 0x010) = g_008303c0;
        *(void**)(p + 0x014) = g_008303b8;
        *(void**)(p + 0x020) = g_008303b0;
        *(void**)(p + 0x024) = g_008303a0;
        *(void**)(p + 0x044) = g_00830390;
        *(void**)(p + 0x064) = g_00830380;
        *(void**)(p + 0x084) = g_00830370;
        *(void**)(p + 0x0a4) = g_00830360;
        *(void**)(p + 0x0c4) = g_00830350;
        *(void**)(p + 0x130) = g_00830340;
        *(void**)(p + 0x150) = g_00830330;
        *(void**)(p + 0x170) = g_00830320;
        *(void**)(p + 0x1c8) = g_00830318;
        *(void**)(p + 0x1f0) = g_0083030c;
        *(void**)(p + 0x1f4) = g_00830304;
        *(void**)(p + 0x1f8) = g_008302f8;

        if (p2)
            ((Local_Notifier_0057ad70*)((char*)p2.get() + 0x170))->removeListener(p + 0x1f8);
    }
};

extern "C" void __fastcall fn_0057ad70(Local_DataModel_0057ad70* self)
{
    self->~Local_DataModel_0057ad70();
}
