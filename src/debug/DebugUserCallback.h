//
// Created by mw on 15.11.26.
//

#ifndef DEBUG_USER_CALLBACK_H
#define DEBUG_USER_CALLBACK_H

#include "dosbox.h"

#if C_DEBUG
#if C_HEAVY_DEBUG

#include <cstdint>
#include <functional>
#include <memory>
#include <sstream>
#include <string>
#include <type_traits>

#include "debug.h"

class DebugUserCallback {
    bool isInitialized = false;

public:
    static char const *name() { return nullptr; }

    static const char *description() {
        return nullptr;
    }

    virtual bool initialize(std::istringstream &ss) = 0;

    virtual void execute() = 0;

    virtual ~DebugUserCallback() = default;

    virtual const char* getName() const { return nullptr; }

    virtual const char* getDescription() const { return ""; }

    bool getIsInitialized() const {
        return this->isInitialized;
    }

protected:
    static void transformToUpper(std::string &string);

    static bool unescapeString(std::string &dest, std::string &src);

    Result<uint32_t> convertHexStringToUint32(std::string& hexNumberString);

    Result<uint32_t> calculateAddressRelativeToComponent(std::string &componentName, uint32_t offset);

    void setInitialized(const bool newInitialized) {
        this->isInitialized = newInitialized;
    }
};

typedef std::function<std::unique_ptr<DebugUserCallback>()> DebugUserCallbackFactory;

struct DEBUG_CallbackClassDefinition {
    DebugUserCallbackFactory factory;
    std::string description;
};

void DEBUG_RegisterCallbackFactory(const char* name, const char* description, DebugUserCallbackFactory factory);

Result<std::unique_ptr<DebugUserCallback>> DEBUG_CreateCallbackObject(const std::string& name);

template <typename T>
void DEBUG_RegisterCallbackClass(const char* name = T::name(), const char* description = T::description()) {
    static_assert(std::is_base_of<DebugUserCallback, T>::value,
                  "callback classes must publicly derive from DebugUserCallback");
    static_assert(std::is_default_constructible<T>::value,
                  "callback classes must have a default constructor");
    DEBUG_RegisterCallbackFactory(name, description, []() -> std::unique_ptr<DebugUserCallback> {
        return std::unique_ptr<DebugUserCallback>(new T());
    });
}

#endif
#endif

#endif //DEBUG_USER_CALLBACK_H
