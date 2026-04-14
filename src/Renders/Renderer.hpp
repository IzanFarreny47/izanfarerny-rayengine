#pragma once

#include "Scene/Scene.hpp"

#include "Integrators/Integrator.hpp"
#include "Integrators/RayCasting.hpp"
#include "Integrators/IntegratorSetup.hpp"
#include "Integrators/IntegratorFactory.hpp"

class Renderer
{
public:
    shared_ptr<Integrator> integrator;

    Renderer()
    {
        integrator = make_shared<RayCasting>();
    };

    ~Renderer() {};

    void setIntegrator(std::string selectedIntegrator)
    {
        integrator = IntegratorFactory::getInstance().createIntegrator(IntegratorFactory::getInstance().getIndexType(selectedIntegrator));
    };

    void render(const std::shared_ptr<Scene> scene, shared_ptr<IntegratorSetup> config, int w, int h, Image &fb);
};
