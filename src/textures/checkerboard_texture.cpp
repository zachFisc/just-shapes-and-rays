#include <textures/checkerboard_texture.hpp>
#include <math.h>

CheckerboardTexture::CheckerboardTexture() {
    colorA = Color({255, 255, 255, 255});
    colorB = Color({0, 0, 0, 255});
}

CheckerboardTexture::CheckerboardTexture(Color cA, Color cB) {
    colorA = cA;
    colorB = cB;
}

Color CheckerboardTexture::sample(Vec3 pos) const {
    long long x = static_cast<long long>(floor(pos.x / scale));
    long long z = static_cast<long long>(floor(pos.z / scale));
    bool colorCheck = (x + z) % 2 != 0;

    return (colorCheck) ? colorA : colorB;

}