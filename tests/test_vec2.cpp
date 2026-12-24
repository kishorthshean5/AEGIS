// Tests for aegis::Vec2: arithmetic, dot/cross, length and normalize.
#include "aegis/math/vec2.hpp"
#include "aegis_test.hpp"

#include <cmath>

using aegis::Vec2;

int main() {
    const Vec2 a{3.0, 4.0};
    const Vec2 b{1.0, -2.0};

    // Arithmetic gives new vectors and leaves inputs unchanged.
    AEGIS_CHECK((a + b == Vec2{4.0, 2.0}));
    AEGIS_CHECK((a - b == Vec2{2.0, 6.0}));
    AEGIS_CHECK((-a == Vec2{-3.0, -4.0}));
    AEGIS_CHECK((a * 2.0 == Vec2{6.0, 8.0}));
    AEGIS_CHECK((2.0 * a == a * 2.0));
    AEGIS_CHECK((a == Vec2{3.0, 4.0}));

    // In-place operators change the left side.
    Vec2 c = a;
    c += b;
    AEGIS_CHECK((c == Vec2{4.0, 2.0}));
    c *= 0.5;
    AEGIS_CHECK((c == Vec2{2.0, 1.0}));

    // constexpr: this is worked out by the compiler, not at run time.
    static_assert(aegis::dot(Vec2{1.0, 0.0}, Vec2{0.0, 1.0}) == 0.0);

    // Dot product: perpendicular is 0, a with itself is length squared.
    AEGIS_CHECK(aegis::dot(a, b) == -5.0);
    AEGIS_CHECK(aegis::dot(a, a) == aegis::length_squared(a));

    // Cross product sign tells left from right.
    const Vec2 east{1.0, 0.0};
    const Vec2 north{0.0, 1.0};
    AEGIS_CHECK(aegis::cross(east, north) == 1.0);   // north is CCW (left)
    AEGIS_CHECK(aegis::cross(north, east) == -1.0);  // east is CW (right)
    AEGIS_CHECK(aegis::cross(a, a) == 0.0);          // parallel

    // Length and distance: the classic 3-4-5 triangle.
    AEGIS_CHECK(aegis::length(a) == 5.0);
    AEGIS_CHECK(aegis::distance(Vec2{1.0, 1.0}, Vec2{4.0, 5.0}) == 5.0);

    // Normalize gives length 1 in the same direction.
    const Vec2 u = aegis::normalized(a);
    AEGIS_CHECK(aegis::approx_equal(u, Vec2{0.6, 0.8}));
    AEGIS_CHECK(std::fabs(aegis::length(u) - 1.0) < 1e-12);

    // A zero vector stays zero instead of becoming NaN.
    const Vec2 z = aegis::normalized(Vec2{});
    AEGIS_CHECK((z == Vec2{0.0, 0.0}));
    AEGIS_CHECK(!std::isnan(z.x) && !std::isnan(z.y));

    // approx_equal: 0.1 + 0.2 is not exactly 0.3, but it is close enough.
    const Vec2 sum = Vec2{0.1, 0.2} + Vec2{0.2, 0.1};
    AEGIS_CHECK(!(sum == Vec2{0.3, 0.3}));
    AEGIS_CHECK(aegis::approx_equal(sum, Vec2{0.3, 0.3}));
    AEGIS_CHECK(!aegis::approx_equal(Vec2{0.0, 0.0}, Vec2{0.0, 0.1}));

    return aegis::test::finish("test_vec2");
}
