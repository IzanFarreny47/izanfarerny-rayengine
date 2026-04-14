#pragma once

#include "Shaders/Shader.hpp"

class ColorShader : public Shader
{
    vec3 kd;
public:
    ColorShader() {};
    ColorShader(const vec3 &diffuse) : kd(diffuse)  {};

    virtual void setDiffuse(const vec3 &diffuse) override { kd = diffuse; };
    virtual vec3 getDiffuse() const override { return kd; };

    virtual vec3 computeLocalModel(Ray ray, vec3 hitPoint, vec3 normal, shared_ptr<Light> light, vec2 uv = vec2(0.0f)) const override
    {   
        //Aquest shader literalment torna un color sòlid, de manera que no cal més que retornar el color difus
        return kd; 
    }
};
