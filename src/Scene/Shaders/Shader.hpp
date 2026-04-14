#pragma once

#include <glm/glm.hpp>
#include "Lights/Light.hpp"
#include "Ray.hpp"

using namespace glm;

class Shader
{
public:
    vec3 ka; // ambient

    Shader()
    {
        ka = vec3(1.0f);
    };
    Shader(const vec3 &ambient) : ka(ambient) {};

    virtual ~Shader() {};

    // "operator =" per la classe  Shader
    Shader &operator=(const Shader &rhs)
    {
        if (this != &rhs)
        { // Evitar autoassignació
          // Copiem els atributs
        }
        return *this; // Retornem *this per permetre assignacions encadenades
    };

    //  part comuna
    virtual vec3 ambient(vec3 globalA) const
    {
        return globalA * ka;
    }

    //  part variable (cada shader)

    virtual vec3 computeLocalModel(Ray ray, vec3 hitPoint, vec3 normal, shared_ptr<Light> light, vec2 uv = vec2(0.0f)) const = 0;
    void setAmbient(const vec3 &ambient) { ka = ambient; };
    vec3 getAmbient() const { return ka; };
    virtual void setDiffuse(const vec3 &diffuse) {};
    virtual vec3 getDiffuse() const { return vec3(0.0f); };
    virtual void setSpecular(const vec3 &specular) {};
    virtual vec3 getSpecular() const { return vec3(0.0f); };
    virtual void setShininess(float shininess) {};
    virtual float getShininess() const { return 0.0f; };
    
    // TO DO Fitxa 2: Cal afeggir el set i get de la textura. 
};
