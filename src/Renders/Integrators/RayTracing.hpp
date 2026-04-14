#pragma once

#include "Integrator.hpp"
#include "IntegratorSetup.hpp"
#include "Scene/Scene.hpp"
#include "Materials/Transparent.hpp"

class RayTracing : public Integrator
{
public:
    RayTracing()
    {
    };

    virtual ~RayTracing()
    {
    };

    virtual glm::vec3 trace(Ray ray, const std::shared_ptr<Scene> scene, const shared_ptr<IntegratorSetup> config) const override;

private:
    //metode recursiu
    glm::vec3 traceRecursive(Ray ray, const std::shared_ptr<Scene> scene, const shared_ptr<IntegratorSetup> config, int depth) const;
};
