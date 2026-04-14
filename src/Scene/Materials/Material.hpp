#pragma once

#include <glm/glm.hpp>
#include <memory>
#include <random>

#include "Utilities/Ray.hpp"
#include "Scene/Shaders/Shader.hpp"
#include "Scene/Shaders/ColorShader.hpp"

using namespace glm;
using namespace std;

// Classe abstracte Material.
// Totes les seves filles hauran de definir el metode abstracte "evaluate" implementat
class Material
{
public:
    // Propietats òptiques generals de qualsevol material
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
    float shininess;

    // Shader: com calcular la reflexió de la llum en aquest material
    std::shared_ptr<Shader> shader;

    Material() : diffuse(1.0f), specular(1.0f), shininess(1.0f)
    {
        shader = nullptr;
    };

    Material(const vec3 &a, const vec3 &d, const vec3 &s, const float sh)
        : ambient(a), diffuse(d), specular(s), shininess(sh)
    {
        shader = nullptr;
    };

    Material(const vec3 &d) : diffuse(d), specular(1.0f), shininess(1.0f)
    {
        shininess = 1.0f;
        shader = nullptr;
    };

    virtual ~Material() {};

    virtual bool scatter(const Ray &r_in, float t, vec3 normal, vec3 &attenuation, Ray &r_out) const = 0;

    void setShader(std::shared_ptr<Shader> s)
    {
        shader = s;
    };

    std::shared_ptr<Shader> getShader() const
    {
        return shader;
    };

    virtual vec3 getAmbient() const { return ambient; };
    virtual vec3 getDiffuse() const { return diffuse; };
    virtual vec3 getDiffuse(vec2 point) const { return diffuse; };
    virtual vec3 getSpecular() const { return specular; };
    virtual vec3 getColor() const { return diffuse; };
    virtual float getShininess() const { return shininess; };

    void setAmbient(const vec3 &a) { ambient = a; };
    void setDiffuse(const vec3 &d) { diffuse = d; };
    void setSpecular(const vec3 &s) { specular = s; };
    void setShininess(float sh) { shininess = sh; };
    

    // "operator =" per la classe  Material
    Material &operator=(const Material &rhs)
    {
        ambient = rhs.ambient;
        diffuse = rhs.diffuse;
        specular = rhs.specular;
        shininess = rhs.shininess;
        shader = rhs.shader;
        return *this;
    };
};
