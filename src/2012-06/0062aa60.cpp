// from server: 100% by Xemicl
// roc-lang: cpp
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
extern "C" {
union _LARGE_INTEGER;
typedef union _LARGE_INTEGER LARGE_INTEGER;
__declspec(dllimport) int __stdcall QueryPerformanceFrequency(LARGE_INTEGER*);
__declspec(dllimport) int __stdcall QueryPerformanceCounter(LARGE_INTEGER*);
struct __timeb64 {
    __int64 time;
    unsigned short millitm;
    short timezone;
    short dstflag;
};
__declspec(dllimport) void __cdecl _ftime64(struct __timeb64*);
}

namespace G3D {
typedef double RealTime;
typedef unsigned __int64 uint64_t;
enum { MINUTE = 60, HOUR = 3600 };

class System {
public:
    char pad0[0x90];
    uint64_t m_start;
    uint64_t m_counterFrequency;
    char pad1[0x20];
    RealTime m_realWorldGetTickTime0;
    void initTime();
};

void System::initTime() {
        if (QueryPerformanceFrequency((LARGE_INTEGER*)&m_counterFrequency)) {
            QueryPerformanceCounter((LARGE_INTEGER*)&m_start);
        }
        struct __timeb64 t;
        _ftime64(&t);
        m_realWorldGetTickTime0 = (RealTime)t.time - t.timezone * G3D::MINUTE + (t.dstflag ? G3D::HOUR : 0);
}
}