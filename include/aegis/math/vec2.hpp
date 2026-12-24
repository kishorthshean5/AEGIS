#pragma once
// Vec2: a 2D vector of doubles. Almost every later module (poses, lidar
// rays, paths) is built on top of this, so it is kept small and exact.
//
// Simple operations are constexpr and live in the header, so the compiler
// can inline them. Anything that needs std::sqrt lives in vec2.cpp.

namespace aegis {

struct Vec2 {
    double x = 0.0;
    double y = 0.0;

    // Member operators that change the vector in place (a += b).
    constexpr Vec2& operator+=(const Vec2& o) { x += o.x; y += o.y; return *this; }
    constexpr Vec2& operator-=(const Vec2& o) { x -= o.x; y -= o.y; return *this; }
    constexpr Vec2& operator*=(double s) { x *= s; y *= s; return *this; }

    // Exact comparison. Use approx_equal() for results of floating maths.
    friend constexpr bool operator==(const Vec2&, const Vec2&) = default;
};

// Free operators return a new vector and leave the inputs alone.
constexpr Vec2 operator+(Vec2 a, const Vec2& b) { return a += b; }
constexpr Vec2 operator-(Vec2 a, const Vec2& b) { return a -= b; }
constexpr Vec2 operator-(const Vec2& a) { return {-a.x, -a.y}; }
constexpr Vec2 operator*(Vec2 a, double s) { return a *= s; }
constexpr Vec2 operator*(double s, Vec2 a) { return a *= s; }

// Dot product: |a||b|cos(angle). Zero means the vectors are perpendicular.
constexpr double dot(const Vec2& a, const Vec2& b) { return a.x * b.x + a.y * b.y; }

// 2D cross product (a scalar): |a||b|sin(angle). Positive means b is
// counter-clockwise from a, which later tells us which way to turn.
constexpr double cross(const Vec2& a, const Vec2& b) { return a.x * b.y - a.y * b.x; }

// Squared length avoids a sqrt, so it is the cheap way to compare distances.
constexpr double length_squared(const Vec2& v) { return dot(v, v); }

double length(const Vec2& v);
double distance(const Vec2& a, const Vec2& b);

// Unit vector in the same direction. A zero vector has no direction, so it
// returns {0, 0} instead of dividing by zero and producing NaN.
Vec2 normalized(const Vec2& v);

// True when each component differs by at most eps. Floating maths rarely
// lands on exact values (0.1 + 0.2 != 0.3), so tests compare this way.
bool approx_equal(const Vec2& a, const Vec2& b, double eps = 1e-9);

}  // namespace aegis
