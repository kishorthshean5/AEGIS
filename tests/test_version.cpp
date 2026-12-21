// First AEGIS test: proves the build, the library link and CTest all work.
#include "aegis/version.hpp"
#include "aegis_test.hpp"

#include <string>

int main() {
    const std::string v = aegis::version_string();

    // The string must match the numbers CMake generated.
    const std::string expected = std::to_string(aegis::kVersionMajor) + "." +
                                 std::to_string(aegis::kVersionMinor) + "." +
                                 std::to_string(aegis::kVersionPatch);
    AEGIS_CHECK(v == expected);

    // "MAJOR.MINOR.PATCH" always has exactly two dots.
    int dots = 0;
    for (char c : v) {
        if (c == '.') ++dots;
    }
    AEGIS_CHECK(dots == 2);

    // Calling twice returns the same cached buffer.
    AEGIS_CHECK(aegis::version_string() == aegis::version_string());

    return aegis::test::finish("test_version");
}
