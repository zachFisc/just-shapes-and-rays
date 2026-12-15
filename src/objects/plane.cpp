#include <objects/plane.hpp>

float Plane::get_tfloor(const Vec3 &origin, const Vec3 &raycast) const {
    switch (coordinate) {
        case PlaneCoordinate::X:
            return (position.x - origin.x)/raycast.x;
        case PlaneCoordinate::Y:
            return (position.y - origin.y)/raycast.y;
        case PlaneCoordinate::Z:
            return (position.z - origin.z)/raycast.z;
    }
    return (position.y - origin.y)/raycast.y;
}

bool Plane::intersect(const Vec3 &origin, const Vec3 &raycast, float &t) const {
    float tFloor = get_tfloor(origin, raycast);
    if (tFloor <= 0.0f) {
        return false;
    }
    t = tFloor;
    return true;
}