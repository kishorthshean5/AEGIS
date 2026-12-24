#include "aegis/math/vec2.hpp"

#include <cmath>

namespace aegis {

double length(const Vec2& v) {
    // std::hypot avoids overflow for very large components.
    return std::hypot(v.x, v.y);
}

double distance(const Vec2& a, const Vec2& b) { return length(b - a); }

Vec2 normalized(const Vec2& v) {
    const double len = length(v);
    if (len == 0.0) {
        return {0.0, 0.0};
    }
    return {v.x / len, v.y / len};
}

bool approx_equal(const Vec2& a, const Vec2& b, double eps) {
    return std::fabs(a.x - b.x) <= eps && std::fabs(a.y - b.y) <= eps;
}

}  // namespace aegis
