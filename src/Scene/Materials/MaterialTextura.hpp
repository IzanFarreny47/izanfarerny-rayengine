#pragma once
#include "Materials/Material.hpp"
#include "Utilities/Image.hpp"

class MaterialTextura : public Material
{
public:
    std::shared_ptr<Image> texture; //la textura en si

    MaterialTextura() {};
    MaterialTextura(const std::string& imagePath);
    virtual ~MaterialTextura();

    virtual bool scatter(const Ray &r_in, float t, vec3 normal, vec3 &attenuation, Ray &r_out) const override;
    
    //Sobreescrivim el getDiffuse que rep les coordenades UV
    virtual vec3 getDiffuse(vec2 uv) const override;
};