#pragma once

#include "glm/glm.hpp"
#include "Scene/Materials/Material.hpp"

using namespace glm;
using namespace std;

class HitData
{
public:
    float t;                  // t del raig on hi ha intersecció
    vec3 p;                   // punt del raig on hi ha la intersecció
    vec3 normal;              // normal en el punt d'intersecció
    vec2 uv;                  // punt 2D per la projeccio de la textura
    shared_ptr<Ray> ray;      // raig que ha fet la intersecció
    shared_ptr<Material> mat; // material de l'objecte que s'ha intersectat

    HitData() : t(std::numeric_limits<float>::infinity()),
                  p(0.0f),
                  normal(0.0f),
                  uv(0.0f), ray(), mat() {}

    // "operator =" per la classe  HitData
    HitData &operator=(const HitData &rhs)
    {
        t = rhs.t;
        p = rhs.p;
        normal = rhs.normal;
        uv = rhs.uv;
        ray = rhs.ray;
        mat = rhs.mat;
        return *this;
    }
    ~HitData() {};
};
