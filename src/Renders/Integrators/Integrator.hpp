#pragma once

#include "Utilities/Ray.hpp"
#include "IntegratorSetup.hpp"
#include "Scene/Scene.hpp"

using namespace std;

class Integrator
{
public:
    Integrator() {};
    ~Integrator() {};

    // Mètode de traçat de rajos
    virtual glm::vec3 trace(Ray ray, const std::shared_ptr<Scene> scene, const shared_ptr<IntegratorSetup> config) const = 0;

    Integrator& operator=(const Integrator& other)
    {
        if (this != &other)
        { // Evitar autoassignació
          // Copiem els atributs
        }
        return *this; // Retornem *this per permetre assignacions encadenades
    }
};
