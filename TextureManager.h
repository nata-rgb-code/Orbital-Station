#pragma once
#include <QOpenGLFunctions_3_3_Core>
#include <QOpenGLTexture>
#include <memory>
#include <array>
class TextureManager {
public:
    void initialize();
    void bind(int index);
private:
    std::array<std::unique_ptr<QOpenGLTexture>,5> textures;
};
