// Tests for angle helpers: unit conversion, wrapping and shortest turn.
#include "aegis/math/angle.hpp"

#include <cmath>

#include "aegis_test.hpp"

using namespace aegis;
using namespace aegis::literals;

namespace {
bool near(double a, double b, double eps = 1e-9) { return std::fabs(a - b) <= eps; }
}  // namespace

int main() {
    // Conversion both ways, and round trip.
    AEGIS_CHECK(near(deg_to_rad(180.0), pi));
    AEGIS_CHECK(near(deg_to_rad(90.0), pi / 2.0));
    AEGIS_CHECK(near(rad_to_deg(pi / 4.0), 45.0));
    AEGIS_CHECK(near(rad_to_deg(deg_to_rad(123.4)), 123.4));

    // Literals give the same numbers as the functions.
    AEGIS_CHECK(near(90_deg, pi / 2.0));
    AEGIS_CHECK(near(-45.5_deg, deg_to_rad(-45.5)));

    // constexpr: conversion is done by the compiler, at zero runtime cost.
    static_assert(deg_to_rad(0.0) == 0.0);

    // Angles already in range stay put.
    AEGIS_CHECK(near(wrap_angle(0.0), 0.0));
    AEGIS_CHECK(near(wrap_angle(1.0), 1.0));
    AEGIS_CHECK(near(wrap_angle(-1.0), -1.0));

    // Full turns are removed, in either direction.
    AEGIS_CHECK(near(wrap_angle(two_pi), 0.0));
    AEGIS_CHECK(near(wrap_angle(270_deg), -90_deg));
    AEGIS_CHECK(near(wrap_angle(-270_deg), 90_deg));
    AEGIS_CHECK(near(wrap_angle(10.0 * two_pi + 0.5), 0.5, 1e-8));

    // Half-open range: +pi maps to -pi, and -pi stays -pi.
    AEGIS_CHECK(near(wrap_angle(pi), -pi));
    AEGIS_CHECK(near(wrap_angle(-pi), -pi));

    // Every result is inside [-pi, pi).
    for (double a = -20.0; a <= 20.0; a += 0.37) {
        const double w = wrap_angle(a);
        AEGIS_CHECK(w >= -pi && w < pi);
    }

    // Shortest turn, including across the +-180 deg seam.
    AEGIS_CHECK(near(angle_diff(90_deg, 0_deg), 90_deg));
    AEGIS_CHECK(near(angle_diff(0_deg, 90_deg), -90_deg));
    AEGIS_CHECK(near(angle_diff(-170_deg, 170_deg), 20_deg));
    AEGIS_CHECK(near(angle_diff(170_deg, -170_deg), -20_deg));
    AEGIS_CHECK(near(angle_diff(1.0, 1.0), 0.0));

    return aegis::test::finish("test_angle");
}
