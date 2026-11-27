//
// Helpers shared by all DebugUserCallback subclasses.
//

#include "DebugUserCallback.h"

#if C_DEBUG
#if C_HEAVY_DEBUG

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstdlib>

#include "logging.h"
#include "debug_config.h"
#include "debug_user_callbacks.h"

extern ComponentListContainer componentContainer;

void DebugUserCallback::transformToUpper(std::string &string) {
    std::transform(string.begin(), string.end(), string.begin(),
                   [](const unsigned char c) { return std::toupper(c); });
}

bool DebugUserCallback::unescapeString(std::string &dest, std::string &src) {
    size_t sourceIndex = 0;
    while (sourceIndex < src.size()) {
        unsigned char newChar;
        char myChar = src[sourceIndex];
        if (myChar == '\\') {
            if (sourceIndex + 1 < src.size()) {
                char nextChar = src[sourceIndex + 1];
                switch (nextChar) {
                    case 'f':
                        newChar = '\f';
                        sourceIndex += 2;
                        break;
                    case 'n':
                        newChar = '\n';
                        sourceIndex += 2;
                        break;
                    case 'r':
                        newChar = '\r';
                        sourceIndex += 2;
                        break;
                    case 't':
                        newChar = '\t';
                        sourceIndex += 2;
                        break;
                    case 'v':
                        newChar = '\v';
                        sourceIndex += 2;
                        break;
                    case '\\':
                        newChar = '\\';
                        sourceIndex += 2;
                        break;
                    case 'x':
                        if (sourceIndex + 3 >= src.size()) {
                            return false;
                        }

                        std::sscanf(src.c_str() + sourceIndex + 2, "%2hhx", &newChar);
                        sourceIndex += 4;
                        break;
                    default:
                        return false;
                }
            } else {
                return false;
            }
        } else {
            newChar = myChar;
            sourceIndex++;
        }

        dest.push_back(newChar);
    }

    return true;
}

Result<uint32_t> DebugUserCallback::convertHexStringToUint32(std::string& hexNumberString) {
    char *end;
    uint32_t number = std::strtoul(hexNumberString.c_str(), &end, 16);
    if (end == hexNumberString.c_str()) {
        DEBUG_ShowMsg("RUNC log: %s is not a hex number\n", hexNumberString.c_str());
        return Result<uint32_t>{false, 0};
    }

    return Result<uint32_t>{true, number};
}

Result<uint32_t> DebugUserCallback::calculateAddressRelativeToComponent(std::string &componentName, uint32_t offset) {
    transformToUpper(componentName);
    const auto it = componentContainer.components.find(componentName);
    if (it == componentContainer.components.end()) {
        LOG_MSG("DEBUG: Unknown component: %s\n", componentName.c_str());
        return Result<uint32_t>{false, 0};
    }

    auto component = it->second;
    if (!component.isLoadAddressSet) {
        LOG_MSG("DEBUG: Component %s is not loaded\n", componentName.c_str());
        return Result<uint32_t>{false, 0};
    }

    if (offset < component.baseAddress || offset > component.baseAddress + component.length) {
        LOG_MSG("DEBUG: Address %X out of range for component %s [%X:%X]\n", offset,
            componentName.c_str(), component.baseAddress, component.baseAddress + component.length);
        return Result<uint32_t>{false, 0};
    }

    auto absoluteOffset = component.loadAddress + (offset - component.baseAddress);
    return Result<uint32_t>{true, absoluteOffset};
}

#endif
#endif
