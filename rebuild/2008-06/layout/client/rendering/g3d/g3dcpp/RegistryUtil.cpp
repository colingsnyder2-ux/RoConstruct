// =============================================================================
// RegistryUtil.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/g3d/g3dcpp/RegistryUtil.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#line 1 ".\\G3Dcpp\\RegistryUtil.cpp"
/**
 @file RegistryUtil.cpp

 @created 2006-04-06
 @edited  2006-04-24

 Copyright 2000-2006, Morgan McGuire.
 All rights reserved.
*/

#include "G3D/platform.h"

// This file is only used on Windows
#ifdef G3D_WIN32

#include "G3D/RegistryUtil.h"
#include "G3D/System.h"

// declare HKEY constants as needed for VC6
#if !defined(HKEY_PERFORMANCE_DATA)
    #define HKEY_PERFORMANCE_DATA       (( HKEY ) ((LONG)0x80000004) )
#endif
#if !defined(HKEY_PERFORMANCE_TEXT)
    #define HKEY_PERFORMANCE_TEXT       (( HKEY ) ((LONG)0x80000050) )
#endif
#if !defined(HKEY_PERFORMANCE_NLSTEXT)
    #define HKEY_PERFORMANCE_NLSTEXT    (( HKEY ) ((LONG)0x80000060) )
#endif

namespace G3D
{

// static helpers
static HKEY getKeyFromString(const char* str, size_t length);

bool RegistryUtil::keyExists(const std::string& key) {
    size_t pos = key.find('\\', 0);
    if ( pos == std::string::npos ) {
        return false;
    }

    HKEY hkey = getKeyFromString(key.c_str(), pos);

    if ( hkey == NULL ) {
        return false;
    }

    debugAssert(key.size() > (pos + 1));
    HKEY openKey;
    int32 result = RegOpenKeyEx(hkey, (key.c_str() + pos + 1), 0, KEY_ALL_ACCESS, &openKey);

    if ( result == ERROR_SUCCESS ) {
        RegCloseKey(openKey);
        return true;
    } else {
        return false;
    }
}

bool RegistryUtil::readInt32(const std::string& key, int32& valueData) {

    size_t pos = key.find('\\', 0);
    if ( pos == std::string::npos ) {
        return false;
    }

    HKEY hkey = getKeyFromString(key.c_str(), pos);

    if ( hkey == NULL ) {
        return false;
    }

    debugAssert(key.size() > (pos + 1));

    size_t valuePos = key.rfind('\\');

    if ( valuePos != std::string::npos ) {
        std::string subKey = key.substr(pos + 1, valuePos - pos - 1);
        std::string value = key.substr(valuePos + 1, key.size() - valuePos);

        HKEY openKey;
        int32 result = RegOpenKeyEx(hkey, subKey.c_str(), 0, KEY_ALL_ACCESS, &openKey);

        if ( result == ERROR_SUCCESS ) {
            uint32 dataSize = sizeof(int32);
            result = RegQueryValueEx(
                openKey,
                value.c_str(),
                NULL,
                NULL,
                reinterpret_cast<LPBYTE>(&valueData),
                reinterpret_cast<LPDWORD>(&dataSize));

            debugAssertM(result == ERROR_SUCCESS, "Could not read registry key value.");

            RegCloseKey(openKey);
            return (result == ERROR_SUCCESS);
        }
    }
    return false;
}

bool RegistryUtil::readBytes(const std::string& key, uint8* valueData, uint32& dataSize) {
    size_t pos = key.find('\\', 0);
    if ( pos == std::string::npos ) {
        return false;
    }

    HKEY hkey = getKeyFromString(key.c_str(), pos);

    if ( hkey == NULL ) {
        return false;
    }

    debugAssert(key.size() > (pos + 1));

    size_t valuePos = key.rfind('\\');

    if ( valuePos != std::string::npos ) {
        std::string subKey = key.substr(pos + 1, valuePos - pos - 1);
        std::string value = key.substr(valuePos + 1, key.size() - valuePos);

        HKEY openKey;
        int32 result = RegOpenKeyEx(hkey, subKey.c_str(), 0, KEY_ALL_ACCESS, &openKey);

        if ( result == ERROR_SUCCESS ) {

            if ( valueData == NULL ) {
                result = RegQueryValueEx(openKey, value.c_str(), NULL, NULL, NULL, reinterpret_cast<LPDWORD>(&dataSize));
            } else {
                result = RegQueryValueEx(
                    openKey,
                    value.c_str(),
                    NULL,
                    NULL,
                    reinterpret_cast<LPBYTE>(&valueData),
                    reinterpret_cast<LPDWORD>(&dataSize));
            }

            debugAssertM(result == ERROR_SUCCESS, "Could not read registry key value.");

            RegCloseKey(openKey);
            return (result == ERROR_SUCCESS);
        }
    }

    return false;
}

bool RegistryUtil::readString(const std::string& key, std::string& valueData) {
    size_t pos = key.find('\\', 0);
    if ( pos == std::string::npos ) {
        return false;
    }

    HKEY hkey = getKeyFromString(key.c_str(), pos);

    if ( hkey == NULL ) {
        return false;
    }

    debugAssert(key.size() > (pos + 1));

    size_t valuePos = key.rfind('\\');

    if ( valuePos != std::string::npos ) {
        std::string subKey = key.substr(pos + 1, valuePos - pos - 1);
        std::string value = key.substr(valuePos + 1, key.size() - valuePos);

        HKEY openKey;
        int32 result = RegOpenKeyEx(hkey, subKey.c_str(), 0, KEY_ALL_ACCESS, &openKey);

        if ( result == ERROR_SUCCESS ) {
            uint32 dataSize = 0;

            result = RegQueryValueEx(openKey, value.c_str(), NULL, NULL, NULL, reinterpret_cast<LPDWORD>(&dataSize));

            if ( result == ERROR_SUCCESS ) {
                char* tmpStr = reinterpret_cast<char*>(System::malloc(dataSize));
                System::memset(tmpStr, 0, dataSize);

                result = RegQueryValueEx(
                    openKey,
                    value.c_str(),
                    NULL,
                    NULL,
                    reinterpret_cast<LPBYTE>(tmpStr),
                    reinterpret_cast<LPDWORD>(&dataSize));

                if ( result == ERROR_SUCCESS ) {
                    valueData = tmpStr;
                }
            }
            debugAssertM(result == ERROR_SUCCESS, "Could not read registry key value.");

            RegCloseKey(openKey);
            return (result == ERROR_SUCCESS);
        }
    }

    return false;
}

bool RegistryUtil::writeInt32(const std::string& key, int32 valueData) {

    size_t pos = key.find('\\', 0);
    if ( pos == std::string::npos ) {
        return false;
    }

    HKEY hkey = getKeyFromString(key.c_str(), pos);

    if ( hkey == NULL ) {
        return false;
    }

    debugAssert(key.size() > (pos + 1));

    size_t valuePos = key.rfind('\\');

    if ( valuePos != std::string::npos ) {
        std::string subKey = key.substr(pos + 1, valuePos - pos - 1);
        std::string value = key.substr(valuePos + 1, key.size() - valuePos);

        HKEY openKey;
        int32 result = RegOpenKeyEx(hkey, subKey.c_str(), 0, KEY_ALL_ACCESS, &openKey);

        if ( result == ERROR_SUCCESS ) {
            result = RegSetValueEx(openKey, value.c_str(), NULL, REG_DWORD, reinterpret_cast<const BYTE*>(&valueData), sizeof(int32));

            debugAssertM(result == ERROR_SUCCESS, "Could not write registry key value.");

            RegCloseKey(openKey);
            return (result == ERROR_SUCCESS);
        }
    }
    return false;
}

bool RegistryUtil::writeBytes(const std::string& key, const uint8* valueData, uint32 dataSize) {
    debugAssert(valueData);

    size_t pos = key.find('\\', 0);
    if ( pos == std::string::npos ) {
        return false;
    }

    HKEY hkey = getKeyFromString(key.c_str(), pos);

    if ( hkey == NULL ) {
        return false;
    }

    debugAssert(key.size() > (pos + 1));

    size_t valuePos = key.rfind('\\');

    if ( valuePos != std::string::npos ) {
        std::string subKey = key.substr(pos + 1, valuePos - pos - 1);
        std::string value = key.substr(valuePos + 1, key.size() - valuePos);

        HKEY openKey;
        int32 result = RegOpenKeyEx(hkey, subKey.c_str(), 0, KEY_ALL_ACCESS, &openKey);

        if ( result == ERROR_SUCCESS ) {

            if (valueData) {
                result = RegSetValueEx(openKey, value.c_str(), NULL, REG_BINARY, reinterpret_cast<const BYTE*>(valueData), dataSize);
            }

            debugAssertM(result == ERROR_SUCCESS, "Could not write registry key value.");

            RegCloseKey(openKey);
            return (result == ERROR_SUCCESS);
        }
    }

    return false;
}

bool RegistryUtil::writeString(const std::string& key, const std::string& valueData) {
    size_t pos = key.find('\\', 0);
    if ( pos == std::string::npos ) {
        return false;
    }

    HKEY hkey = getKeyFromString(key.c_str(), pos);

    if ( hkey == NULL ) {
        return false;
    }

    debugAssert(key.size() > (pos + 1));

    size_t valuePos = key.rfind('\\');

    if ( valuePos != std::string::npos ) {
        std::string subKey = key.substr(pos + 1, valuePos - pos - 1);
        std::string value = key.substr(valuePos + 1, key.size() - valuePos);

        HKEY openKey;
        int32 result = RegOpenKeyEx(hkey, subKey.c_str(), 0, KEY_ALL_ACCESS, &openKey);

        if ( result == ERROR_SUCCESS ) {
            result = RegSetValueEx(
                openKey,
                value.c_str(),
                NULL,
                REG_SZ,
                reinterpret_cast<const BYTE*>(valueData.c_str()),
                (valueData.size() + 1));
            debugAssertM(result == ERROR_SUCCESS, "Could not write registry key value.");

            RegCloseKey(openKey);
            return (result == ERROR_SUCCESS);
        }
    }

    return false;
}

// static helpers
static HKEY getKeyFromString(const char* str, uint32 length) {
    debugAssert(str);

    if (str) {
        if ( strncmp(str, "HKEY_CLASSES_ROOT", length) == 0 ) {
            return HKEY_CLASSES_ROOT;
        } else if  ( strncmp(str, "HKEY_CURRENT_CONFIG", length) == 0 ) {
            return HKEY_CURRENT_CONFIG;
        } else if  ( strncmp(str, "HKEY_CURRENT_USER", length) == 0 ) {
            return HKEY_CURRENT_USER;
        } else if  ( strncmp(str, "HKEY_LOCAL_MACHINE", length) == 0 ) {
            return HKEY_LOCAL_MACHINE;
        } else if  ( strncmp(str, "HKEY_PERFORMANCE_DATA", length) == 0 ) {
            return HKEY_PERFORMANCE_DATA;
        } else if  ( strncmp(str, "HKEY_PERFORMANCE_NLSTEXT", length) == 0 ) {
            return HKEY_PERFORMANCE_NLSTEXT;
        } else if  ( strncmp(str, "HKEY_PERFORMANCE_TEXT", length) == 0 ) {
            return HKEY_PERFORMANCE_TEXT;
        } else if  ( strncmp(str, "HKEY_CLASSES_ROOT", length) == 0 ) {
            return HKEY_CLASSES_ROOT;
        } else {
            return NULL;
        }
    } else {
        return NULL;
    }
}

} // namespace G3D

#endif // G3D_WIN32
