#pragma once

#include "Materials/Material.hpp"
#include <glm/glm.hpp>

class Transparent : public Material
{
public:
    Transparent() {};
    Transparent(const vec3 &color);
    Transparent(const vec3 &a, const vec3 &d, const vec3 &s, const float k, float kt, float nu_t);
    virtual ~Transparent();

    void setKt(float k) { kt = k; };
    float getKt() const { return kt; };
    void setNuT(float n) { nu_t = n; };
    float getNuT() const { return nu_t; };
    void setDMax(float d) { d_max = d;};
    float getDMax() const {return d_max;};

    virtual bool scatter(const Ray &r_in, float t, vec3 normal, vec3 &attenuation, Ray &r_out) const override;
    virtual vec3 getDiffuse(vec2 point) const override;

private:
    float kt = 0.5f;   //coeficient de transparencia
    float nu_t = 1.5f; //index de refraccio
    float d_max = 2.0f; //distancia maxima que la llum pot recorrer per dins
};