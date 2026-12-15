// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast /I{headers}/../../../src/2008-06 /I{headers}/../../../tools/rbxgs/Client/App
#include <intrin.h>
#define Connection Connection_00595370
#define SharedCount SharedCount_00595370
#define CountBase CountBase_00595370
// STOPGAP local-class-name unit for 00595370 (boost signals connection dtor: if(controlling) disconnect(); then weak/shared count release)
// from server: 100% by auto (src/2008-06/00595370.cpp is a roc-lib marker only; body derived from the 2008 exe asm)
struct CountBase {
    virtual void unused();
    virtual void dispose();
    virtual void destroy();
    long use_count;
    long weak_count;
};

struct SharedCount {
    CountBase* pi;
    ~SharedCount()
    {
        CountBase* p = pi;
        if (p) {
            if (_InterlockedDecrement(&p->use_count) == 0) {
                p->dispose();
                if (_InterlockedDecrement(&p->weak_count) == 0)
                    p->destroy();
            }
        }
    }
};

struct Connection {
    int reserved[2]; // INFERRED: 8 bytes before the count (offset of count is 8 in the exe)
    SharedCount count;
    bool controlling;
    void disconnect();
    ~Connection();
};

Connection::~Connection()
{
    if (controlling)
        disconnect();
}
