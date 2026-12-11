// from server: 100% by Xemicl
// roc-lang: cpp
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
#include <string>
namespace G3D {
enum G3DEndian { G3D_BIG_ENDIAN, G3D_LITTLE_ENDIAN };
class System {
public:
    typedef bool (*OutOfMemoryCallback)(size_t, bool);
    bool m_initialized;
    int m_cpuSpeed;
    bool m_hasCPUID;
    bool m_hasRDTSC;
    bool m_hasMMX;
    bool m_hasSSE;
    bool m_hasSSE2;
    bool m_hasSSE3;
    bool m_has3DNOW;
    bool m_has3DNOW2;
    bool m_hasAMDMMX;
    std::string m_cpuVendor;
    int m_numCores;
    std::string m_appDataDir;
    G3DEndian m_machineEndian;
    std::string m_cpuArch;
    std::string m_operatingSystem;
    __int64 m_start;
    __int64 m_counterFrequency;
    std::string m_version;
    OutOfMemoryCallback m_outOfMemoryCallback;
    double m_realWorldGetTickTime0;
    unsigned int m_highestCPUIDFunction;
    System();
    void init();
};
System::System() :
    m_initialized(false),
    m_cpuSpeed(0),
    m_hasCPUID(false),
    m_hasRDTSC(false),
    m_hasMMX(false),
    m_hasSSE(false),
    m_hasSSE2(false),
    m_hasSSE3(false),
    m_has3DNOW(false),
    m_has3DNOW2(false),
    m_hasAMDMMX(false),
    m_cpuVendor("Uninitialized"),
    m_numCores(1),
    m_machineEndian(G3D_LITTLE_ENDIAN),
    m_cpuArch("Uninitialized"),
    m_operatingSystem("Uninitialized"),
    m_version("Uninitialized"),
    m_outOfMemoryCallback(0),
    m_realWorldGetTickTime0(0),
    m_highestCPUIDFunction(0) {
    init();
}
}