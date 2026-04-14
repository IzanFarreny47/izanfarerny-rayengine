#include "Renderer.hpp"
#include <glm/gtc/random.hpp>

void Renderer::render(const std::shared_ptr<Scene> scene, shared_ptr<IntegratorSetup> config, int w, int h, Image &fb)
{
    fb.resize(w, h);
    float scale = tan(glm::radians(scene->camera->fov) / 2.0f);
    float aspectRatio = static_cast<float>(w) / h;

    //calcula el vector de direcció des de la càmera al VRP i la resta d'eixos de la càmera
    glm::vec3 cameraDirection = glm::normalize(scene->camera->position - (scene->camera->vrp));
    glm::vec3 cameraRight = glm::normalize(glm::cross(glm::vec3(0.0f, 1.0f, 0.0f), cameraDirection));
    glm::vec3 cameraUp = glm::cross(cameraDirection, cameraRight);

    for (int y = 0; y < h; y++)
    {
        std::cout << "\r [ " << (int)(100 * (y + 1) / h) << "% ] Rendering in progress " << std::flush;

        for (int x = 0; x < w; x++)
        {

            //Ara enlloc de mirar un unic raig, en llencem varis i en fem el promig com es demana a la fitxa
            glm::vec3 pixelColor(0.0f);
            for (int s = 0; s < config->raysPerPixel; s++) //Aqui agafem el que es demana de rays per pixels que modifiquem a la gui
            {
                //per a cada pixel el que fem és un offset aleatori per a cada raig
                float offsetX = (config->raysPerPixel > 1) ? glm::linearRand(0.0f, 1.0f) : 0.5f;
                float offsetY = (config->raysPerPixel > 1) ? glm::linearRand(0.0f, 1.0f) : 0.5f;

                //calcula les coordenades uv per a cada pixel
                float u = (2.0f * (x + offsetX)) / w - 1.0f;
                float v = 1.0f - 2.0f * (y + offsetY) / h;

                //ajusta aspecte i fov
                u = u * scale * aspectRatio;
                v = v * scale;

                //genera el raig per a cada pixel
                glm::vec3 rayDirection = glm::normalize(-cameraDirection + u * cameraRight + v * cameraUp);
                Ray ray(scene->camera->position, rayDirection);

                //i aqui és on acumulem el color triat per a cada pixel, 
                pixelColor += integrator->trace(ray, scene, config);
            }

            //ara per obtenir el color final del pixel en questio fem el promig 
            pixelColor /= static_cast<float>(config->raysPerPixel);

            pixelColor = glm::clamp(pixelColor, 0.0f, 1.0f);

            fb.setPixelColor(x, y, pixelColor);
        }
    }
}
