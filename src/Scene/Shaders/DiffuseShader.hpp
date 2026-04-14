#pragma once

#include "Shaders/Shader.hpp"

class DiffuseShader : public Shader
{
public:
    DiffuseShader() {};
    DiffuseShader(const vec3 &color) { this->kd = color; };

    virtual void setDiffuse(const vec3 &diffuse) override { kd = diffuse; };//overrides perque no torni el default
    virtual vec3 getDiffuse() const override { return kd; };

    virtual vec3 computeLocalModel(Ray ray, vec3 hitPoint, vec3 normal, shared_ptr<Light> light, vec2 uv = vec2(0.0f)) const override
    {
        
        //Aquest vector determina la firecció del hitpoint, basicament el punt on la llum colisiona amb l'objecte
        vec3 L = light->directionFrom(hitPoint); 
        //producte escalar entre la normal i L (cosinus de l'angle)
        //fem servir max(0, dot) perquè si l'angle és superior a 90 graus, no hi ha llum directa

        float cosinus = glm::max(0.0f, dot(normalize(normal), normalize(L)));
        
        //El color final serà la suma del color del material multiplicat epl cosinus que hem calculta previament
        //el light ID ens dona la intensitat del color de la llum
        return kd * light->getId() * cosinus;
        

       
    }

private:
    vec3 kd; 
};