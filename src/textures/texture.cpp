#include <textures/texture.hpp>

Color Texture::sample(Vec3 pos) const {
    (void) pos;
    return color;   
}