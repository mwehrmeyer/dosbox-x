#ifndef RECORDCHARPBYREG_H
#define RECORDCHARPBYREG_H

#include <cstdint>

#include "../DebugUserCallback.h"

#if C_DEBUG
#if C_HEAVY_DEBUG

#include <sstream>

class RecordCharPByReg : public DebugUserCallback {
public:
    RecordCharPByReg() = default;

    bool initialize (std::istringstream &ss) override;

    void execute () override;

private:
    uint32_t* getReferenceToRegister(std::string registerName);

    std::string targetString;
    uint32_t *registerReference;
};

#endif
#endif

#endif //MY_CALLBACK2_H
