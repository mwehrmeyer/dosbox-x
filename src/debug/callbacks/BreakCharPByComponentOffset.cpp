#include "BreakCharPByComponentOffset.h"

#if C_DEBUG
#if C_HEAVY_DEBUG

#include <cctype>

#include "logging.h"
#include "mem.h"
#include "regs.h"
#include "paging.h"
#include "debug_inc.h"
#include "debug_user_callbacks.h"

bool BreakCharPByComponentOffset::initialize(std::istringstream &ss) {
    std::string componentName;
    std::string offsetString;
    std::string untreatedString;

    uint32_t offset;

    if (!(ss >> componentName >> offsetString >> untreatedString)) {
        DEBUG_ShowMsg("Usage: %s <component> <offset> <string>\n", name());
        return false;
    }

    transformToUpper(componentName);

    std::string stringPart;
    while (ss >> stringPart) {
        untreatedString += " " + stringPart;
    }

    const Result<uint32_t> result = convertHexStringToUint32(offsetString);
    if (!result.success) {
        return false;
    }
    offset = result.value;

    if (!unescapeString(escapedTargetString, untreatedString)) {
        return false;
    }

    const Result<uint32_t> variableAddressResult = calculateAddressRelativeToComponent(componentName, offset);
    if (!variableAddressResult.success) {
        return false;
    }

    address = variableAddressResult.value;

    setInitialized(true);
    return true;
}

void BreakCharPByComponentOffset::execute () {
    if (!getIsInitialized()) {
        LOG_MSG("DEBUG: Callback %s is not initialized\n", name());
        return;

    }

    uint32_t stringPointer;
    if (mem_readd_checked((PhysPt) GetAddress(SegValue(ds), address), &stringPointer)) {
        LOG_MSG("DEBUG: %X is not mapped.\n", address);
        return;
    }

    for (size_t i = 0; i < escapedTargetString.size(); i++) {
        uint8_t haystackChar;
        if (mem_readb_checked((PhysPt) GetAddress(SegValue(ds), stringPointer + (uint32_t) i), &haystackChar)) {
            return;
        }

        uint8_t escapedTargetChar = i < escapedTargetString.size() ? (uint8_t) escapedTargetString[i] : 0;
        if (tolower(escapedTargetChar) != tolower(haystackChar)) {
            return;
        }
    }

    DEBUG_RequestBreak();
}

#endif
#endif
