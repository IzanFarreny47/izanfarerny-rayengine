#include "Materials/MaterialTextura.hpp"

MaterialTextura::MaterialTextura(const std::string& imagePath) : Material()
{
    //la imatge de la ruta
    texture = std::make_shared<Image>(imagePath.c_str());
}

MaterialTextura::~MaterialTextura() {}

bool MaterialTextura::scatter(const Ray &r_in, float t, vec3 normal, vec3 &attenuation, Ray &r_out) const
{
    //no reflecteix
    return false;
}

vec3 MaterialTextura::getDiffuse(vec2 uv) const
{
    //Si la imatge s'ha carregat bé, retornem el color de la textura
    if (texture && texture->getData()) {
        return texture->getPixelColor(uv);
    }
    //si falla negre
    return vec3(0.0f, 0.0f, 0.0f); 
}