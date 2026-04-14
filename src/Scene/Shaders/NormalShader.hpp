#pragma once

#include "Shaders/Shader.hpp"

class NormalShading : public Shader
{
public:
    NormalShading() {};
    NormalShading(const vec3 &ambient) : Shader(ambient) {};

    virtual vec3 computeLocalModel(Ray ray, vec3 hitPoint, vec3 normal, shared_ptr<Light> light, vec2 uv = vec2(0.0f)) const override
    {
        //El normalShading depen literlament de la normal de cada punt de l'objecte.
        //Ja que genera un color respecte la normal, per aixo el return es depenent de la nomral i del color base.
        return 0.5f * (normal + vec3(1.0f));
    }
};
