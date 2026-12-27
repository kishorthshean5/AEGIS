#include "aegis/math/angle.hpp"

#include <cmath>

namespace aegis {

double wrap_angle(double rad) {
    // Shift so the target range becomes [0, 2pi), take the remainder,
    // then shift back. std::fmod keeps the sign of its input, so a
    // negative remainder needs one extra 2pi to land in [0, 2pi).
    double r = std::fmod(rad + pi, two_pi);
    if (r < 0.0) {
        r += two_pi;
    }
    // Rounding can make a tiny negative r plus 2pi equal exactly 2pi,
    // which would give +pi and break the half-open range.
    if (r >= two_pi) {
        r -= two_pi;
    }
    return r - pi;
}

double angle_diff(double to, double from) { return wrap_angle(to - from); }

}  // namespace aegis
