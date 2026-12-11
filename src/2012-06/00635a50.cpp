// from server: 100% by Xemicl
// roc-lang: cpp
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
#include <string>
namespace G3D {
typedef unsigned char uint8;
typedef signed char int8;
enum G3DEndian { G3D_BIG_ENDIAN, G3D_LITTLE_ENDIAN };
class System {
public:
    char pad[0x50];
    G3DEndian      m_machineEndian;
    static System& instance();
    inline static G3DEndian machineEndian() {
        return instance().m_machineEndian;
    }
};
class BinaryOutput {
private:
    std::string     m_filename;
    bool            m_committed;
    int             m_beginEndBits;
    int8            m_bitString;
    int             m_bitPos;
    bool            m_swapBytes;
    G3DEndian       m_fileEndian;
    uint8*          m_buffer;
    int             m_bufferLen;
    int             m_maxBufferLen;
    int             m_pos;
    bool            m_init;
    size_t          m_alreadyWritten;
    bool            m_ok;
public:
    BinaryOutput(
        const std::string&  filename,
        G3DEndian           fileEndian);
    void setEndian(G3DEndian fileEndian);
    void commit(bool flush = true);
};
inline void BinaryOutput::setEndian(G3DEndian fileEndian) {
    m_fileEndian = fileEndian;
    m_swapBytes = (fileEndian != System::machineEndian());
}
BinaryOutput::BinaryOutput(
    const std::string&  filename,
    G3DEndian           fileEndian) {
    m_pos = 0;
    m_alreadyWritten = 0;
    setEndian(fileEndian);
    m_filename = filename;
    m_buffer = 0;
    m_bufferLen = 0;
    m_maxBufferLen = 0;
    m_beginEndBits = 0;
    m_bitString = 0;
    m_bitPos = 0;
    m_committed = false;
    m_ok = true;    
    commit(false);
    m_committed = false;
}
}