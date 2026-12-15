#include <objects/object.hpp>
#include <stdexcept>
#include <cmath>

#pragma once

class Cube: public Object {
    protected:
        float width = 0;
        float height = 0;
        float depth = 0;

        /** Throws if any side length is not positive. */
        static void check_size(float w, float h, float d) {
            if (w <= 0.0f || h <= 0.0f || d <= 0.0f) throw std::invalid_argument("Cube width, height and depth must be positive");
        }

    public:
        /** Creates a box at the given position with the given width, height, depth and the default texture. */
        Cube(Vec3 pos, float w, float h, float d) {
            check_size(w, h, d);
            position = pos;
            width = w;
            height = h;
            depth = d;
        }
        /** Creates a box at the given position with the given width, height, depth and color. */
        Cube(Vec3 pos, float w, float h, float d, Color c) {
            check_size(w, h, d);
            position = pos;
            width = w;
            height = h;
            depth = d;
            texture = std::make_shared<Texture>(c);
        }
        /** Creates a cube (all sides equal) at the given position with the given side length and color. */
        Cube(Vec3 pos, float size, Color c) {
            check_size(size, size, size);
            position = pos;
            width = size;
            height = size;
            depth = size;
            texture = std::make_shared<Texture>(c);
        }
        /** Destroys the cube. */
        ~Cube() {}
        /** Finds the nearest forward-ray intersection with this cube. */
        bool intersect(const Vec3 &origin, const Vec3 &raycast, float &t) const override;
        /** Returns the outward normal of the face the given point lies on. */
        Vec3 get_surface_normal(const Vec3 &point) const override {
            Vec3 d = point - position; // Offset from the center to the point.

            // find the calculation for each face, using halved values for uneven box
            float nx = std::fabs(d.x) / (width / 2.0f); 
            float ny = std::fabs(d.y) / (height / 2.0f);
            float nz = std::fabs(d.z) / (depth / 2.0f);

            // return the correct face corresponding to the calculations
            if (nx >= ny && nx >= nz) return Vec3(d.x > 0 ? 1.0f : -1.0f, 0.0f, 0.0f); // Left or right face.
            if (ny >= nz) return Vec3(0.0f, d.y > 0 ? 1.0f : -1.0f, 0.0f); // Top or bottom face.
            return Vec3(0.0f, 0.0f, d.z > 0 ? 1.0f : -1.0f); // Front or back face.
        }
        /** Samples the cube's texture at the given position. */
        const Color sample(Vec3 pos) const override {return texture->sample(pos);}
};
