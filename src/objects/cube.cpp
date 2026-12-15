#include <objects/cube.hpp>
#include <algorithm>

/**
 * @param origin the origin of the raycast in world space.
 * @param dir the direction of the raycast in world space.
 * @param t the distance from the origin to the point of intersection, if it exists.
 */
bool Cube::intersect(const Vec3 &origin, const Vec3 &dir, float &t) const {
    Vec3 half = Vec3(width / 2.0f, height / 2.0f, depth / 2.0f);
    Vec3 min_corner = position - half; // The corner with the smallest x, y and z.
    Vec3 max_corner = position + half; // The corner with the largest x, y and z.

    // calculate when the ray enters and exits
    float tx1 = (min_corner.x - origin.x) / dir.x; // Distances along the ray to the two x faces.
    float tx2 = (max_corner.x - origin.x) / dir.x;
    if (tx1 > tx2) std::swap(tx1, tx2); // Make tx1 the face the ray enters through, and tx2 the one it exits through.

    float ty1 = (min_corner.y - origin.y) / dir.y; // Same for the two y faces.
    float ty2 = (max_corner.y - origin.y) / dir.y;
    if (ty1 > ty2) std::swap(ty1, ty2);

    float tz1 = (min_corner.z - origin.z) / dir.z; // Same for the two z faces.
    float tz2 = (max_corner.z - origin.z) / dir.z;
    if (tz1 > tz2) std::swap(tz1, tz2);

    // find when the ray in inside the box
    float t_near = std::max({tx1, ty1, tz1}); // The ray is only inside the box once it has entered all three pairs of faces.
    float t_far = std::min({tx2, ty2, tz2}); // It leaves the box as soon as it exits any pair.

    // find whether if its a hit or miss
    if (t_near > t_far) return false; // It exits one pair before entering another, so it's a miss.
    if (t_far < 0.0f) return false; // The whole box is behind the ray, so it's a miss.

    t = (t_near > 0.0f) ? t_near : t_far; // Use the entry point, or the exit point if the ray starts inside the box.

    return true;
}
