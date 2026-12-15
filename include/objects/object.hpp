#include <textures/texture.hpp>
#include <vec3.hpp>
#include <memory>

#pragma once

// F) A class that uses inheritance and polymorphism, overriding at least one function.

class Object {
    protected:
        Vec3 position;
        std::shared_ptr<Texture> texture = std::make_shared<Texture>();
        // Texture texture;
    public:
        /** Tests a ray against the object and writes the nearest nonnegative hit distance. */
        virtual bool intersect(const Vec3 &origin, const Vec3 &raycast, float &t) const = 0;
        /** Allows derived objects to be safely destroyed through an Object pointer. */
        virtual ~Object() {};
        /** Returns the object's position. */
        const Vec3 get_position() const {return position;}
        const void set_position(Vec3 pos) {position = pos;}
        /** Returns the surface normal at a world-space point on this object. */
        virtual Vec3 get_surface_normal(const Vec3 &point) const = 0;
        /** Samples the object's surface color at a world-space position. */
        virtual const Color sample(Vec3 pos) const = 0;
        /** Returns the object's texture. */
        const Texture get_texture() const {return *texture;}
};
