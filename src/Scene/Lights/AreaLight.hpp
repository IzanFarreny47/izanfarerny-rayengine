#pragma once

#include "Light.hpp"
#include <cstdlib> // Per a la funció rand()

/*
 * Classe AreaLight que hereta de Light.
 * Aquesta classe representa una llum amb àrea per generar penombres.
 * */
class AreaLight : public Light
{
public:
    AreaLight();
    
    
    AreaLight(vec3 posicio, vec3 Ia, vec3 Id, vec3 Is, float a, float b, float c, 
              vec3 u_dir, vec3 v_dir, float w, float h, int samples);
              
    virtual ~AreaLight() {}

    
    vec3 getPos() const { return pos; }
    void setPos(vec3 pos) { this->pos = pos; }
    int getNumSamples() const { return numSamples; }

    // metode per obtenir un punt aleatori dins de l'area de la llum
    vec3 getRandomPoint() const;

    
    virtual vec3 directionFrom(vec3 point) const override;
    virtual float distanceFrom(vec3 point) const override;
    virtual float attenuation(vec3 point) const override;

private:
    vec3 pos;
    float a, b, c;
    
    vec3 u;       
    vec3 v;
    float width;
    float height;
    int numSamples;
};