#include <iostream>
#include <math.h>

#define PI 3.141592

#pragma once

class Vec3 {
    public:
        float x = 0, y = 0, z = 0;
        /** Constructs a zero-initialized vector. */
        Vec3() {};
        /** Constructs a vector from its three components. */
        Vec3(float vx, float vy, float vz): x(vx), y(vy), z(vz) {};
        /** Returns the dot product with another vector. */
        float dot(const Vec3& r) const;
        /** Returns a unit-length copy, or zero when this vector has zero length. */
        Vec3 normalize() const;

        // E) At least 4 overloaded operators for a class you wrote.
        
        /** Adds another vector component-wise. */
        Vec3 operator+(const Vec3& r) const {return Vec3(x+r.x, y+r.y, z+r.z);}

        /** Subtracts another vector component-wise. */
        Vec3 operator-(const Vec3& r) const {return Vec3(x-r.x, y-r.y, z-r.z);}

        Vec3 operator-() const {return Vec3(-x, -y, -z);}

        /** Multiplies this vector component-wise by another vector. */
        Vec3 operator*(const Vec3& r) const {return Vec3(x*r.x, y*r.y, z*r.z);}
        /** Scales this vector by a scalar. */
        Vec3 operator*(const float a) const {return Vec3(x*a, y*a, z*a);}
        /** Writes the vector components to a stream. */
        friend std::ostream& operator<<(std::ostream& os, const Vec3 &v) {
            return (os << "("  << v.x << ", " << v.y << ", " << v.z << ")");
        }

        /** Returns the squared length of this vector. */
        float length_squared() const {return x*x+y*y+z*z;}
        float length() const {return std::sqrt(length_squared());}
        
        Vec3 rotation() const {return Vec3(atan(z/y), atan(z/x), atan(y/x));}
        float xy_theta() const {return atan(y/x);}
        float xz_theta() const {return atan(z/x);}
        float yz_theta() const {return atan(z/y);}

        static Vec3 cross(const Vec3& a, const Vec3& b) {
        return Vec3(
            a.y * b.z - a.z * b.y,
            a.z * b.x - a.x * b.z,
            a.x * b.y - a.y * b.x
            );
        }


        Vec3 rotateY(float angle) {
            float rad = angle * PI / 180.0f;
            float cosA = cos(rad);
            float sinA = sin(rad);
            return { x * cosA + z * sinA, y, -x * sinA + z * cosA };
        }

        Vec3 rotateX(float angle) {
            float rad = angle * PI / 180.0f;
            float cosA = cos(rad);
            float sinA = sin(rad);
            return { x, y * cosA - z * sinA, y * sinA + z * cosA };
        }
        
};

