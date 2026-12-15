#include <objects/sphere.hpp>
#include <iostream>

/**
 * @param origin the origin of the raycast in world space.
 * @param dir the direction of the raycast in world space.
 * @param t the distance from the origin to the point of intersection, if it exists.
 */
bool Sphere::intersect(const Vec3 &origin, const Vec3 &dir, float &t) const {
    Vec3 center_to_origin = origin - position;

    float a = dir.dot(dir); // Squared length of direction. Should be 1 if dir is normalized.

    float b = center_to_origin.dot(dir) * 2.0f; // Describes how the ray's direction lines up with the origin's position relative to the sphere center. Helps indicate whether the ray is heading away or away, and affects if a hit can occur.

    float c = center_to_origin.dot(center_to_origin) - (radius*radius); // Squared distance to center minus squared radius. If c>0, the origin is outside. If c==0 it's on the surface. If c<0, it's inside.

    float discriminant = b*b - 4*a*c; // A quadratic formula to determine how many ray-sphere intersections are made. Negative means none, zero means tangent, positive means 2. They still could be behind the ray's origin.  

    if (discriminant < 0) return false; // Discriminant is negative, so it's a miss.

    float sqrtDisc = std::sqrt(discriminant); 
    float t0 = (-b-sqrtDisc) / (2*a); // The nearer intersection with the sphere.
    float t1 = (-b + sqrtDisc) / (2*a); // The further intersection with the sphere.

    if (t0 < 0.0f) t0 = t1; // If t0 is less than zero (aka before the start of the ray), try assigning t1 to it.
    if (t0 < 0.0f) return false; // Both intersection points are behind the ray, so it's a miss.

    t = t0; // Assign the distance to the collision point.

    return true;
}