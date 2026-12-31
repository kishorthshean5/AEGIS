#pragma once
// Pose2D: where a robot is (x, y) and which way it faces (theta), in one
// frame. Every pose answers "where is frame B, seen from frame A?", so the
// same type describes the robot in the world, a lidar on the robot, or a
// goal relative to the robot.
//
// theta is in radians and always kept in [-pi, pi) by wrap_angle, so two
// poses that face the same way always store the same heading.

#include "aegis/math/vec2.hpp"

namespace aegis {

struct Pose2D {
    double x = 0.0;
    double y = 0.0;
    double theta = 0.0;  // heading in radians, counter-clockwise from +x

    constexpr Vec2 position() const { return {x, y}; }
};

// Build a pose with its heading wrapped, so callers can pass 270 deg or
// -450 deg and still get a tidy theta.
Pose2D make_pose(double x, double y, double theta);

// Unit vector the pose is facing: (cos theta, sin theta).
Vec2 heading_vector(const Pose2D& p);

// Turn a point given in the pose's own frame into the parent frame.
// Example: a lidar hit 2 m straight ahead of a robot at (1, 1) facing
// +y lands at (1, 3) in the world. Rotate first, then translate.
Vec2 transform_point(const Pose2D& p, const Vec2& local);

// The opposite: a point in the parent frame, seen from the pose.
// Answers "is the goal ahead of me or beside me?"
Vec2 inverse_transform_point(const Pose2D& p, const Vec2& world);

// Chain two poses. If `a` is the robot in the world and `b` is a sensor
// on the robot, compose(a, b) is the sensor in the world.
// Order matters: compose(a, b) is generally not compose(b, a).
Pose2D compose(const Pose2D& a, const Pose2D& b);

// The pose that undoes `p`: compose(p, inverse(p)) is the identity pose.
// If p is the robot seen from the world, inverse(p) is the world seen
// from the robot.
Pose2D inverse(const Pose2D& p);

// Relative pose of `to` seen from `from`: compose(inverse(from), to).
// This is how a planner asks "where is the goal relative to me?"
Pose2D relative(const Pose2D& from, const Pose2D& to);

// Position within eps on each axis, and heading within eps using the
// shortest turn, so pi - tiny and -pi count as equal.
bool approx_equal(const Pose2D& a, const Pose2D& b, double eps = 1e-9);

}  // namespace aegis
