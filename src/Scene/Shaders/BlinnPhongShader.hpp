#pragma once
#include "Shaders/Shader.hpp"
#include <iostream>
class BlinnPhongShader : public Shader
{
public:
    BlinnPhongShader() {};

    virtual void setDiffuse(const vec3 &diffuse) override { kd = diffuse; }
    virtual vec3 getDiffuse() const override { return kd; }
    virtual void setSpecular(const vec3 &specular) override { ks = specular; }
    virtual vec3 getSpecular() const override { return ks; }
    virtual void setShininess(float shininess) override { this->shininess = shininess; }
    virtual float getShininess() const override { return shininess; }

    virtual vec3 computeLocalModel(Ray ray, vec3 hitPoint, vec3 normal, shared_ptr<Light> light, vec2 uv = vec2(0.0f)) const override{
        //vector del punt de la superficie cap a la llum (ens diu d'on ve la llum des del punt d'interseccio)
        vec3 L = normalize(light->directionFrom(hitPoint));

        //normal a la superfície en el punt d'interseccio (representa l'orientacio de la superficie)
        vec3 N = normalize(normal);

        //vector del punt de la superfcie cap a l'observador (com que el raig va de la camera cap a l'objecte, la direccio inversa es cap a la camera)
        vec3 V = normalize(-ray.direction);

        //component ambient: llum indirecta que afecta tot l'objecte per igual
        vec3 ambient = ka * light->getIa(); 

        //Component difusa: depen de l'angle entre N i L
        //com mes perpendicular és la llum a la superficie, mes il·luminacio rep
        float diff = glm::max(0.0f, dot(N, L)); //0.0f evita valors que provenen de la llum que ve pel darrere (theta)
        vec3 diffuse = kd * light->getId() * diff;

        //vector mig entre L i V 
        //l'especular es maxim quan H coincideix amb N (l'observador veu el reflex perfecte)
        vec3 H = normalize(L + V);

        //Component especular: brillantor concentrada al voltant de la direccio de reflexio
        
        float spec = glm::pow(glm::max(0.0f, dot(N, H)), shininess);
        vec3 specular = ks * light->getIs() * spec;

        //factor d'atenuacio: la llum s'atenua amb la distancia
        float att = light->attenuation(hitPoint);

       
        //la component ambient no s'ha de atenuar per distancia
        return ambient + att * (diffuse + specular);
    }

private:
    vec3 kd = vec3(0.8f);   //coeficient difus del material (color base)
    vec3 ks = vec3(1.0f);   //coeficient especular del material (color de la brillantor)
    float shininess = 32.0f; //exponent especular (concentració del reflex)
};