#pragma once

#include "Shaders/Shader.hpp"

class ToonShader : public Shader
{
public:
    ToonShader() {};
    ToonShader(const vec3 &color) { this->kd = color; };

    virtual void setDiffuse(const vec3 &diffuse) override { kd = diffuse; };//overrides perque no torni el default
    virtual vec3 getDiffuse() const override { return kd; };

    virtual vec3 computeLocalModel(Ray ray, vec3 hitPoint, vec3 normal, shared_ptr<Light> light, vec2 uv = vec2(0.0f)) const override
    {
        
        //Aquest vector determina la direcció del hitpoint, basicament el punt on la llum colisiona amb l'objecte
        vec3 L = light->directionFrom(hitPoint); 

        float cosinus = glm::max(0.0f, dot(normalize(normal), normalize(L)));
        
        //Pel ToonShader, enlloc de multiplicar simplement hem de agafar el cosinus i 
        //discretitza-lo de manera que segon l'angle el color vari, però amb menys tonalitat.

        //Com veiem aqui, com més gran l'angle, més il·luminació, i al revés.
        if (cosinus > 0.95f) {
            return kd * light->getId() * 1.0f; //iluminacó a tope
        } else if (cosinus > 0.5f) {
            return kd * light->getId() * 0.7f;
        } else if (cosinus > 0.25f) {
            return kd * light->getId() * 0.4f;
        } else {
            return kd * light->getId() * 0.1f; //iluminació molt baixa
        }      

       
    }

private:
    vec3 kd; 
};