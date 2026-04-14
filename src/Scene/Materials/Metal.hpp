#pragma once

#include "Materials/Material.hpp"

class Metal : public Material
{
public:
    Metal() {};
    Metal(const vec3 &color);
    Metal(const vec3 &a, const vec3 &d, const vec3 &s, const float k);
    virtual ~Metal();

    virtual bool scatter(const Ray &r_in, float t, vec3 normal, vec3 &attenuation, Ray &r_out) const override;

    virtual vec3 getDiffuse(vec2 point) const override;
};
