#include "aegis/version.hpp"

#include <string>

namespace aegis {

const char* version_string() {
    // Built once on first call, then reused. A function-local static is
    // initialised thread-safely since C++11, and returning c_str() is safe
    // because the string lives until the program ends.
    static const std::string text = std::to_string(kVersionMajor) + "." +
                                    std::to_string(kVersionMinor) + "." +
                                    std::to_string(kVersionPatch);
    return text.c_str();
}

}  // namespace aegis
