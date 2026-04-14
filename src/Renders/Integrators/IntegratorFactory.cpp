#include "Integrators/IntegratorFactory.hpp"

shared_ptr<Integrator> IntegratorFactory::createIntegrator(INTEGRATOR_TYPES t)
{
    shared_ptr<Integrator> i;
    switch (t)
    {
    case RAYCASTING:
        i = make_shared<RayCasting>();
        break;
    case RAYTRACING:
        i = make_shared<RayTracing>();
        break;
    default:
        break;
    }
    return i;
}

IntegratorFactory::INTEGRATOR_TYPES IntegratorFactory::getIndexType(shared_ptr<Integrator> o)
{
    if (dynamic_pointer_cast<RayCasting>(o) != nullptr)
    {
        return INTEGRATOR_TYPES::RAYCASTING;
    }
    if (dynamic_pointer_cast<RayTracing>(o) != nullptr)
    {
        return INTEGRATOR_TYPES::RAYTRACING;
    }
    return INTEGRATOR_TYPES::RAYCASTING;
}

IntegratorFactory::INTEGRATOR_TYPES IntegratorFactory::getIndexType(const std::string &s)
{
    if (s == "RAYCASTING")
    {
        return INTEGRATOR_TYPES::RAYCASTING;
    }
    if (s == "RAYTRACING")
    {
        return INTEGRATOR_TYPES::RAYTRACING;
    }
    if (s == "PATHTRACING")
    {
        return INTEGRATOR_TYPES::PATHTRACING;
    }
    if (s == "RAYMARCHING")
    {
        return INTEGRATOR_TYPES::RAYMARCHING;
    }
    return INTEGRATOR_TYPES::RAYCASTING;
}
