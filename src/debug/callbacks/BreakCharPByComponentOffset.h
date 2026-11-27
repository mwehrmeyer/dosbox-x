#ifndef BREAK_CHARP_BY_COMPONENT_OFFSET_H
#define BREAK_CHARP_BY_COMPONENT_OFFSET_H

#include "../DebugUserCallback.h"

#if C_DEBUG
#if C_HEAVY_DEBUG

#include <cstdint>
#include <sstream>
#include <string>

class BreakCharPByComponentOffset : public DebugUserCallback {

public:
    static char const *name() { return "break_charp_by_component_offset"; }

    static const char *description() {
        return "Halts debugger when component:offset contains a pointer to the given string";
    }

    BreakCharPByComponentOffset() = default;

    bool initialize(std::istringstream &ss) override;

    void execute () override;

private:
    std::string escapedTargetString;
    uint32_t address = 0;

};

#endif
#endif

#endif //BREAK_CHARP_BY_COMPONENT_OFFSET_H
