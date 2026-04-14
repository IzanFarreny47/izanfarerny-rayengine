#pragma once

#include <nlohmann/json.hpp>

#include "Integrator.hpp"
#include "RayCasting.hpp"
#include "RayTracing.hpp"

using namespace std;
using nlohmann::json;

class IntegratorFactory
{
    IntegratorFactory() {};

public:
    typedef enum
    {
        RAYCASTING,
        RAYTRACING,
        PATHTRACING,
        RAYMARCHING
    } INTEGRATOR_TYPES;

    static IntegratorFactory &getInstance()
    {
        static IntegratorFactory instance;
        return instance;
    }

    shared_ptr<Integrator> createIntegrator(INTEGRATOR_TYPES t);

    INTEGRATOR_TYPES getIndexType(shared_ptr<Integrator> o);
    INTEGRATOR_TYPES getIndexType(const std::string &s);
};
