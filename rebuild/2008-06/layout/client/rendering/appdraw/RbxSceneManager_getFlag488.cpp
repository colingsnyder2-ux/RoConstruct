// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
struct Ogre_RbxSceneManager {
    char pad0[488];
    bool m_flag : 1;

    bool getFlag();
};

bool Ogre_RbxSceneManager::getFlag() {
    return this->m_flag;
}
// native-flags: /O2 /GS- /MD
// native-profile: vendor
