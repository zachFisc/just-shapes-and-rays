#ifndef CHECKERBOARDTEXTURE_H
#include <textures/texture.hpp>

#define CHECKERBOARDTEXTURE_H
class CheckerboardTexture: public Texture {
    private:
        float scale = 50;
        Color colorA;
        Color colorB;
    public:
        CheckerboardTexture();
        CheckerboardTexture(Color cA, Color cB);
        Color sample(Vec3 pos) const override;
};

#endif