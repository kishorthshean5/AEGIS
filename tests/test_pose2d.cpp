// Tests for Pose2D: transforms, composition, inverse and relative poses.
#include "aegis/geometry/pose2d.hpp"

#include <cmath>

#include "aegis/math/angle.hpp"
#include "aegis_test.hpp"

using namespace aegis;
using namespace aegis::literals;

namespace {
bool near(double a, double b, double eps = 1e-9) { return std::fabs(a - b) <= eps; }
}  // namespace

int main() {
    // make_pose wraps the heading, so 270 deg is stored as -90 deg.
    const Pose2D p270 = make_pose(0.0, 0.0, 270_deg);
    AEGIS_CHECK(near(p270.theta, -90_deg));

    // Facing +y, the heading vector points up.
    AEGIS_CHECK(approx_equal(heading_vector(make_pose(0, 0, 90_deg)), Vec2{0.0, 1.0}));

    // A point 2 m ahead of a robot at (1, 1) facing +y is at (1, 3).
    const Pose2D robot = make_pose(1.0, 1.0, 90_deg);
    AEGIS_CHECK(approx_equal(transform_point(robot, {2.0, 0.0}), Vec2{1.0, 3.0}));
    // A point 1 m to the robot's left (local +y) is at (0, 1).
    AEGIS_CHECK(approx_equal(transform_point(robot, {0.0, 1.0}), Vec2{0.0, 1.0}));

    // inverse_transform_point undoes transform_point.
    const Vec2 local{0.7, -1.3};
    AEGIS_CHECK(approx_equal(inverse_transform_point(robot, transform_point(robot, local)), local));
    // The world point (1, 3) is 2 m straight ahead of the robot.
    AEGIS_CHECK(approx_equal(inverse_transform_point(robot, {1.0, 3.0}), Vec2{2.0, 0.0}));

    // Compose: robot at (1, 0) facing +y, sensor 0.5 m ahead facing right
    // (-90 deg on the robot). The sensor ends up at (1, 0.5) facing +x.
    const Pose2D base = make_pose(1.0, 0.0, 90_deg);
    const Pose2D sensor = make_pose(0.5, 0.0, -90_deg);
    AEGIS_CHECK(approx_equal(compose(base, sensor), make_pose(1.0, 0.5, 0.0)));

    // Order matters: swapping gives a different pose.
    AEGIS_CHECK(!approx_equal(compose(base, sensor), compose(sensor, base)));

    // Headings wrap when composed: 170 + 30 = 200 deg, stored as -160 deg.
    const Pose2D turned = compose(make_pose(0, 0, 170_deg), make_pose(0, 0, 30_deg));
    AEGIS_CHECK(near(turned.theta, -160_deg));

    // A pose composed with its inverse is the identity, both ways round.
    const Pose2D q = make_pose(3.0, -2.0, 135_deg);
    const Pose2D identity{};
    AEGIS_CHECK(approx_equal(compose(q, inverse(q)), identity));
    AEGIS_CHECK(approx_equal(compose(inverse(q), q), identity));

    // relative: a goal at (3, 1) facing +y, seen from a robot at (1, 1)
    // facing +y, is 2 m straight ahead with no turn needed.
    const Pose2D goal = make_pose(1.0, 3.0, 90_deg);
    AEGIS_CHECK(approx_equal(relative(robot, goal), make_pose(2.0, 0.0, 0.0)));

    // approx_equal treats headings near +pi and -pi as the same.
    AEGIS_CHECK(approx_equal(Pose2D{0, 0, pi - 1e-12}, Pose2D{0, 0, -pi}));

    return aegis::test::finish("test_pose2d");
}
