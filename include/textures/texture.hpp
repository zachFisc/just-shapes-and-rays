#include <vec3.hpp>

#pragma once

struct Color {
    float r;
    float g;
    float b;
    float a;
    /** Returns this color with its RGB channels multiplied by the given factor. */
    Color apply_brightness(float i) {
        return Color(
            r*i,
            g*i,
            b*i,
            a
        );
    };

    Color modulate(const Color& c) {
        float t = c.a / 255.0f;
        return Color(
            r * (1-t) + c.r * t,
            g * (1-t) + c.g * t,
            b * (1-t) + c.b * t,
            a
        );
    };

    Color lerp(const Color& c, float t) {
        return Color(
            r * (1-t) + r * t,
            g * (1-t) + g * t,
            b * (1-t) + b * t,
            a * (1-t) + a * t
        );
    };
};

class Texture {
    Color color;
    public:
        /** Creates a texture with the default red color. */
        Texture(): color({255,0,0,255}) {};
        /** Creates a solid-color texture. */
        Texture(Color c): color(c) {};
        virtual ~Texture() = default;
        /** Returns the texture color at the given position. */
        virtual Color sample(Vec3 pos) const;
};