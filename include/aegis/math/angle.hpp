#pragma once
// Angles and units. AEGIS stores every angle in radians, because that is
// what std::sin, std::cos and std::atan2 expect. Degrees are only for
// people: config files, logs and tests that read more clearly as "90 deg".

#include <numbers>

namespace aegis {

// C++20 gives an exact-as-possible pi, so nobody types 3.14159 by hand.
inline constexpr double pi = std::numbers::pi;
inline constexpr double two_pi = 2.0 * std::numbers::pi;

constexpr double deg_to_rad(double deg) { return deg * (pi / 180.0); }
constexpr double rad_to_deg(double rad) { return rad * (180.0 / pi); }

// Wrap any angle into [-pi, pi). A robot that turns left ten full times is
// still facing the same way, so headings are kept in one fixed range.
// Half-open on purpose: +pi and -pi are the same direction, and the range
// has to pick exactly one of them.
double wrap_angle(double rad);

// Shortest signed turn that takes heading `from` to heading `to`, in
// [-pi, pi). Positive means turn counter-clockwise (left). Plain to - from
// is wrong near the seam: from 170 deg to -170 deg is +20 deg, not -340.
double angle_diff(double to, double from);

// User-defined literals, so code can say 90.0_deg or 45_deg and get
// radians. They live in their own namespace and are opted in with
// `using namespace aegis::literals;`.
namespace literals {
constexpr double operator""_deg(long double deg) { return deg_to_rad(static_cast<double>(deg)); }
constexpr double operator""_deg(unsigned long long deg) { return deg_to_rad(static_cast<double>(deg)); }
}  // namespace literals

}  // namespace aegis
