#include <vec3.hpp>
#include <math.h>

float Vec3::dot(const Vec3& r) const {
    return x*r.x + y*r.y + z*r.z;
}

Vec3 Vec3::normalize() const {
    float len = std::sqrt(x*x + y*y + z*z);
    if (len == 0) {
        return Vec3(0,0,0);
    }
    return Vec3(x/len, y/len, z/len);
}