#include <vec3.hpp>
#include <textures/texture.hpp>
#include <objects/object.hpp>
#include <stdexcept>

#pragma once

/**
 * A flat, horizontal rectangle lying at a fixed y level (parallel to Plane).
 * Its position is the center; width spans the x axis and depth spans the z axis.
 * A square is a Rectangle whose width and depth are equal.
 */
class Rectangle : public Object {
    protected:
        float width;
        float depth;

        // helper to check for negative/zero values
        static void check_size(float w, float d) {
            if (w <= 0.0f || d <= 0.0f) throw std::invalid_argument("Rectangle width and depth must be positive");
        }

    public:
        /** Creates a rectangle at the given position with the default texture. */
        Rectangle(Vec3 pos, float w, float d): width(w), depth(d) {
            check_size(w, d);
            position = pos;
        }
        /** Creates a rectangle at the given position with the given dimensions and color. */
        Rectangle(Vec3 pos, float w, float d, Color c): width(w), depth(d) {
            check_size(w, d);
            position = pos;
            texture = std::make_shared<Texture>(c);
        }

        /** Destroys the rectangle. */
        ~Rectangle() {}

        /** Finds the nearest forward-ray intersection with this rectangle. */
        bool intersect(const Vec3 &origin, const Vec3 &raycast, float &t) const override;

        /** Returns the normal of this horizontal rectangle. */
        Vec3 get_surface_normal(const Vec3 &point) const override {
            (void) point;
            return Vec3(0.0f, 1.0f, 0.0f);
        }
        /** Samples the rectangle's texture at the given position. */
        const Color sample(Vec3 pos) const override {return texture->sample(pos);}
};
