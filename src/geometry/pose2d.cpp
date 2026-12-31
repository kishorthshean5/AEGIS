#include "aegis/geometry/pose2d.hpp"

#include <cmath>

#include "aegis/math/angle.hpp"

namespace aegis {

Pose2D make_pose(double x, double y, double theta) { return {x, y, wrap_angle(theta)}; }

Vec2 heading_vector(const Pose2D& p) { return {std::cos(p.theta), std::sin(p.theta)}; }

Vec2 transform_point(const Pose2D& p, const Vec2& local) {
    // Standard 2D rotation by theta, then shift by the pose's position.
    const double c = std::cos(p.theta);
    const double s = std::sin(p.theta);
    return {p.x + c * local.x - s * local.y,
            p.y + s * local.x + c * local.y};
}

Vec2 inverse_transform_point(const Pose2D& p, const Vec2& world) {
    // Undo the steps in reverse order: shift back first, then rotate by
    // -theta. cos(-t) = cos(t) and sin(-t) = -sin(t), so only signs flip.
    const double dx = world.x - p.x;
    const double dy = world.y - p.y;
    const double c = std::cos(p.theta);
    const double s = std::sin(p.theta);
    return {c * dx + s * dy, -s * dx + c * dy};
}

Pose2D compose(const Pose2D& a, const Pose2D& b) {
    // b's position is expressed in a's frame, so move it into a's parent
    // frame; the headings simply add.
    const Vec2 pos = transform_point(a, b.position());
    return make_pose(pos.x, pos.y, a.theta + b.theta);
}

Pose2D inverse(const Pose2D& p) {
    // The parent's origin, seen from p, with the heading turned back.
    const Vec2 pos = inverse_transform_point(p, {0.0, 0.0});
    return make_pose(pos.x, pos.y, -p.theta);
}

Pose2D relative(const Pose2D& from, const Pose2D& to) { return compose(inverse(from), to); }

bool approx_equal(const Pose2D& a, const Pose2D& b, double eps) {
    return std::fabs(a.x - b.x) <= eps && std::fabs(a.y - b.y) <= eps &&
           std::fabs(angle_diff(a.theta, b.theta)) <= eps;
}

}  // namespace aegis
