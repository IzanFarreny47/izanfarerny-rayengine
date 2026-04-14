#pragma once

#include "Integrator.hpp"
#include "IntegratorSetup.hpp"
#include "Scene/Scene.hpp"

class RayCasting : public Integrator
{
public:
    RayCasting()
    {
    };

    virtual ~RayCasting()
    {
    };

    virtual glm::vec3 trace(Ray ray, const std::shared_ptr<Scene> scene, const shared_ptr<IntegratorSetup> config) const override;
};
