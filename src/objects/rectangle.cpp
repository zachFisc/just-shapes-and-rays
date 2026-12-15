#include <objects/rectangle.hpp>
#include <cmath>

bool Rectangle::intersect(const Vec3 &origin, const Vec3 &raycast, float &t) const {
    // Same as Plane: distance along the ray to the rectangle's y level.
    float tHit = (position.y - origin.y) / raycast.y;
    if (tHit <= 0.0f) {
        return false;
    }

    // Only count the hit if it lands inside the rectangle's x/z bounds.
    Vec3 hit = origin + raycast * tHit;
    if (std::fabs(hit.x - position.x) > width / 2.0f || std::fabs(hit.z - position.z) > depth / 2.0f) {
        return false;
    }

    t = tHit;
    return true;
}
