#pragma once

#include <GLFW/glfw3.h>

#include <memory>
#include <vector>
#include <chrono>

#include "Scene/Scene.hpp"
#include "Setup.hpp"
#include "Renders/Renderer.hpp"
#include "Resources/DataService.hpp"

using namespace std;

class Controller
{
private:
    static Controller* instancePtr;

    shared_ptr<Scene> scene;
    shared_ptr<Setup> setup;
    shared_ptr<Renderer> renderer;

    shared_ptr<DataService> dataService;

    // Frame buffer
    shared_ptr<Image> framebuffer;

    float renderTimeMs = 0.0f; // Temps de renderització en ms

    // Default constructor private
    Controller();

public:
    // bool needsToRender = true;

    // Deleting copy constructor
    Controller(const Controller& obj) = delete;

    static Controller* getInstance();

    float getRenderTime() { return renderTimeMs; }

    shared_ptr<Scene> getScene() { return scene; }
    shared_ptr<Setup> getSetup() { return setup; }
    shared_ptr<Renderer> getRenderer() { return renderer; }

    void setScene(shared_ptr<Scene> s)
    {
        scene = s;
    }

    void setSetup(shared_ptr<Setup> s)
    {
        setup = s;
        if (scene)
        {
            updateAllLights();
            updateGlobalAmbientLight();
            updateIntegrator();
            updateCamera();
            updateBoundingBox();
        }
    }

    void setRenderer(shared_ptr<Renderer> r) { renderer = r; }

    void refresh();
    void renderScene();

    bool saveImage(const char* filename);
    bool saveAnimation(const char* animationBaseName);
    bool loadScene(const char* filename);

    void update(int nframe) { scene->update(nframe); };

    void updateAllLights() { scene->updateLights(setup->lights); };
    void updateGlobalAmbientLight() { scene->setGlobalAmbientLight(setup->globalAmbientLight); };
    void updateIntegrator() { renderer->setIntegrator(setup->selectedIntegrator); };
    void updateCamera() { scene->setCamera(setup->camera); };
    void updateBoundingBox() { 
        scene->setBoundingBoxActivated(
            setup->integratorSetup->boundingBoxActivated
        ); 
    }
    void generateRandomSpheres(int numSpheres) { scene->generateRandomSpheres(numSpheres); };
};