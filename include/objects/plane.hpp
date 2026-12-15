#include <vec3.hpp>
#include <textures/texture.hpp>
#include <textures/checkerboard_texture.hpp>
#include <objects/object.hpp>

#pragma once

enum PlaneCoordinate {
    X,
    Y,
    Z
};

// I) A smart pointer to automatically manage memory, without using new and delete.

class Plane : public Object {
    PlaneCoordinate coordinate = PlaneCoordinate::Y;

    float get_tfloor(const Vec3 &origin, const Vec3 &raycst) const;

    public:
        /** Creates a plane at the given position with the default texture. */
        Plane(Vec3 pos) {
            position = pos;
        };
        /** Creates a plane at the given position with a solid color. */
        Plane(Vec3 pos, Color col) {
            position = pos;
            texture = std::make_shared<Texture>(col);
        };
        /** Creates a plane at the given position with two solid colors */
        Plane(Vec3 pos, Color colA, Color colB) {
            position = pos;
            texture = std::make_shared<CheckerboardTexture>(colA, colB);
        }

        void set_coordinate(PlaneCoordinate pc) {
            coordinate = pc;
        }

        /** Finds the forward-ray intersection with this plane. */
        bool intersect(const Vec3 &origin, const Vec3 &raycast, float &t) const override;
        /** Returns the upward normal of this horizontal plane. */
        Vec3 get_surface_normal(const Vec3 &point) const override {
            (void) point;
            switch (coordinate) {
                case PlaneCoordinate::X:
                    return Vec3(-1.0f, 0.0f, 0.0f);
                case PlaneCoordinate::Y:
                    return Vec3(0.0f, -1.0f, 0.0f);
                case PlaneCoordinate::Z:
                    return Vec3(0.0f, 0.0f, -1.0f);
            }
            return Vec3(0.0f, -1.0f, 0.0f);
        }
        /** Samples the plane's texture at the given position. */
        const Color sample(Vec3 pos) const override {
            Vec3 rotated_pos;
            switch (coordinate) {
                case PlaneCoordinate::X:
                    rotated_pos = Vec3(pos.y, 0.0f, pos.z);
                    break;
                case PlaneCoordinate::Y:
                    rotated_pos = pos;
                    break;
                case PlaneCoordinate::Z:
                    rotated_pos = Vec3(pos.x, 0.0f, pos.y);
                    break;
            }
            return texture->sample(rotated_pos);
        }
};