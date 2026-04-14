#define GL_SILENCE_DEPRECATION

#include "Controller.hpp"

Controller *Controller::instancePtr = nullptr;

Controller *Controller::getInstance()
{
    if (!instancePtr)
    {
        instancePtr = new Controller();
    }
    return instancePtr;
}

Controller::Controller()
{
    // Es creen el word i el setup per defecte
    scene = make_shared<Scene>();
    renderer = make_shared<Renderer>();
    framebuffer = make_shared<Image>(800, 600, 3);
}

void Controller::refresh()
{
    // Clear del framebuffer d'OpenGL
    glClear(GL_COLOR_BUFFER_BIT);
    glDrawPixels(setup->viewportWidth, setup->viewportHeight, GL_RGB, GL_UNSIGNED_BYTE, framebuffer->getData());
}

// Funció per renderitzar el món virtual
void Controller::renderScene()
{
    auto start = std::chrono::high_resolution_clock::now(); // ⏱️ Inici del cronòmetre

    // Crida a la funció que renderitza el món
    renderer->render(scene, setup->integratorSetup, setup->viewportWidth, setup->viewportHeight, *framebuffer);
    refresh();
    
    auto end = std::chrono::high_resolution_clock::now(); // ⏱️ Final del cronòmetre
    std::chrono::duration<float, std::milli> duration = end - start;
    renderTimeMs = duration.count(); // ⏱️ Guardem el temps en ms
}

bool Controller::saveImage(const char *filename)
{
    std::cout << "Guardant el fitxer a: " << filename << std::endl;
    framebuffer->saveImage(filename);
    return false;
}

bool Controller::saveAnimation(const char *animationBaseName)
{
    if (animationBaseName != nullptr)
    {
        std::cout << "Generant i Guardant animació a: " << animationBaseName << "_XXX.png" << std::endl;
        int numFrames = 4;
        scene->generateAnimation(numFrames);
        for (int i = 0; i < numFrames; i++)
        {
            char framePath[256];
            snprintf(framePath, sizeof(framePath), "%s_%03d.png", animationBaseName, i);
            scene->update(i);
            renderer->render(scene, setup->integratorSetup, setup->viewportWidth, setup->viewportHeight, *framebuffer);
            framebuffer->saveImage(framePath);
            std::cout << "Frame guardat a: " << framePath << std::endl;
        }
    }
    return false;
}

bool Controller::loadScene(const char *filename)
{
    std::cout << "Carregant escena des de: " << filename << std::endl;
    try
    {
        DataService::getInstance().loadFromFile(filename, *scene, *setup);
        // Update all the relevant components after loading a new scene
        updateCamera();
        updateGlobalAmbientLight();
        updateIntegrator();
        scene->computeSceneGlobalBox();
        updateBoundingBox();  
    }
    catch (const std::runtime_error &e)
    {
        std::cerr << "Error al cargar la escena: " << e.what() << std::endl;
        return false;
    }
    catch (const std::exception &e)
    {
        std::cerr << "Error al cargar la escena: " << e.what() << std::endl;
        return false;
    }
    return true;
}
