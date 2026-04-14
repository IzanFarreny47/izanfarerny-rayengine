#pragma once

#include "Shaders/Shader.hpp"
#include "Utilities/Image.hpp"
#include <memory>

class TextureShader : public Shader
{
public:
    std::shared_ptr<Image> textureImage; // Guardem la imatge aquí

    TextureShader() { textureImage = nullptr; };
    TextureShader(std::shared_ptr<Image> image) : textureImage(image) {};

    virtual vec3 computeLocalModel(Ray ray, vec3 hitPoint, vec3 normal, shared_ptr<Light> light, vec2 uv = vec2(0.0f)) const override
    {
        if (textureImage && textureImage->getData()) {
            //Retornem el color de la textura en les coordenades de textura (u,v) del punt intersecat
            return textureImage->getPixelColor(uv);
        }
        //Si la textura no s'ha carregat correctament, retornem magenta perquè es vegi l'error
        return vec3(1.0f, 0.0f, 1.0f); 
    }
};