#include <objects/object.hpp>
#include <math.h>
#include <stdexcept>

#pragma once

class Sphere: public Object {
    protected:
        float radius;
        
    public:
        // C) Throwing and catching at least two types of exception.
        // D) A class with access specifiers, at least one constructor, and a destructor.
        /** Creates a sphere at the given position with the default texture. */
        Sphere(Vec3 pos, float r) {
            if (r <= 0.0f) throw std::invalid_argument("Sphere radius must be positive");
            position = pos;
            radius = r;
        }
        /** Creates a sphere at the given position with the given radius and color. */
        Sphere(Vec3 pos, float r, Color c) {
            if (r <= 0.0f) throw std::invalid_argument("Sphere radius must be positive");
            position = pos;
            radius = r;
            texture = std::make_shared<Texture>(c);
        }
        /** Destroys the sphere. */
        ~Sphere() {}
        /** Finds the nearest forward-ray intersection with this sphere. */
        bool intersect(const Vec3 &origin, const Vec3 &raycast, float &t) const override;
        /** Returns the outward radial normal at the given point. */
        Vec3 get_surface_normal(const Vec3 &point) const override {
            return (point - position).normalize();
        }
        /** Samples the sphere's texture at the given position. */
        const Color sample(Vec3 pos) const override {return texture->sample(pos);}
};