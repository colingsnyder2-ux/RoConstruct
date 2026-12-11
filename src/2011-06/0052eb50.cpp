// from server: 92% by GuyWithAComputer_
namespace RBX {
namespace Network {
struct ProfiledRakPeer {
    int __cdecl f_0052eb50(const unsigned short* arg0, void* arg1);
};
}
}

int RBX::Network::ProfiledRakPeer::f_0052eb50(const unsigned short* arg0, void* arg1) {
    unsigned int v0 = *(unsigned short*)arg0;
    void** v1 = *(void***)arg1;
    void* v2 = v1[3];
    unsigned short* v3 = *(unsigned short**)v2;
    unsigned int v4 = v3[5];
    if (v0 < v4) {
        return -1;
    }
    return v0 != v4;
}
