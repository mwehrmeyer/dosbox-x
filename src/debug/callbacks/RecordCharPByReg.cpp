#include "RecordCharPByReg.h"

#include "../debug_user_callbacks.h"

#if C_DEBUG
#if C_HEAVY_DEBUG

#include "regs.h"

#include <iostream>

uint32_t* RecordCharPByReg::getReferenceToRegister(std::string registerName) {
    std::string registerNameCopy = registerName;
    this->transformToUpper(registerNameCopy);

    if (registerNameCopy == "EAX") {
        return &reg_eax;
    } else if (registerNameCopy == "EBX") {
        return &reg_ebx;
    } else if (registerNameCopy == "EDX") {
        return &reg_edx;
    } else if (registerNameCopy == "ESI") {
        return &reg_esi;
    } else if (registerNameCopy == "EDI") {
        return &reg_edi;
    }

    DEBUG_ShowMsg("Unknown register: %s\n", registerName.c_str());
    return nullptr;
}

bool RecordCharPByReg::initialize (std::istringstream &ss) {
    std::string registerName;
    std::string unescapedTargetString;
    std::string unescapedTargetStringFragment;

    if (!(ss >> registerName >> unescapedTargetString)) {
        DEBUG_ShowMsg("Some bullshit who cares\n");
        return false;
    }

    registerReference = getReferenceToRegister(registerName);
    if (registerReference == nullptr) {
        return false;
    }

    while (ss >> unescapedTargetStringFragment) {
        unescapedTargetString = targetString + " " + unescapedTargetStringFragment;
    }

    unescapeString(targetString, unescapedTargetStringFragment);

    this->setInitialized(true);
    return true;
}

void RecordCharPByReg::execute () {
    std::cout << "please!";
}

#endif
#endif
