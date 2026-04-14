#include "RayTracing.hpp"
#include <glm/gtc/constants.hpp>

glm::vec3 RayTracing::trace(Ray ray, const std::shared_ptr<Scene> scene, const shared_ptr<IntegratorSetup> config) const
{
    return traceRecursive(ray, scene, config, 0);
}

glm::vec3 RayTracing::traceRecursive(Ray ray, const std::shared_ptr<Scene> scene, const shared_ptr<IntegratorSetup> config, int depth) const
{
    HitData info; //variable que contindrà la informació de la intersecció
    
    if (scene->hit(ray, ray.tmin, ray.tmax, info)){
        
        //utilitzem el mètode de l'escena que ja itera sobre les llums, aplica ombres i suma l'ambient
        glm::vec3 finalColor = scene->computeLocalLightingFactor(ray, info, config->shadowEnabled);
            
        //si estem per sota de la profunditat màxima, intentem tirar un raig secundari
        if (depth < config->maxDepth - 1) {
            vec3 attenuation;
            Ray r_out;
            
            //Nomes fem la recursio si el material ens dona un raig secundari
            if (info.mat->scatter(ray, info.t, info.normal, attenuation, r_out)) {
                
                
                glm::vec3 recursiveColor = traceRecursive(r_out, scene, config, depth + 1);
                
                auto transparent = dynamic_pointer_cast<Transparent>(info.mat);
                if (transparent != nullptr) {
                    float kt = transparent->getKt();
                    finalColor = (1.0f - kt) * finalColor + attenuation * recursiveColor;
                } else {
                    finalColor += attenuation * recursiveColor;
                }
            }
        }
        
        return glm::clamp(finalColor, 0.0f, 1.0f);
    }

    if (depth > 0) {
        //return scene->globalAmbientLight;
    }
    //Aqui tenim el cas de que el raig no acabi impactant amb res
    //De manera que retornem le color de fons
    glm::vec3 pixelColor(0.0f);
    vec3 ray2 = normalize(ray.direction);
    //Si el background està desactivta torenm el color ambient
    if (!config->backgroundEnabled)
    {
        pixelColor = scene->globalAmbientLight;
    }
    else
    {   //Si el background està activat, mirem si és un color o una textura
        if (config->backgroundType == IntegratorSetup::COLOR)
        {
            float bgc = 0.5f * (ray2.y + 1.0f);
            bgc = std::clamp(bgc, 0.0f, 1.0f);
            pixelColor = config->backgroundColorBottom * (1.0f - bgc) + config->backgroundColorTop * bgc;
        }
        //Si el background és una textura, mirem les coordenades UV segons la direcció del raig i obtenim el color de la textura
        else if (config->backgroundType == IntegratorSetup::TEXTURE)
        {
            if (config->backgroundImage != nullptr)
            {
                float pi = glm::pi<float>();
                float u = 0.5f + (std::atan2(ray2.z, ray2.x) / (2.0f * pi));
                float v = 0.5f + (std::asin(ray2.y) / pi);
                glm::vec2 coordenadesUV(u, v);
                pixelColor = config->backgroundImage->getPixelColor(coordenadesUV);
            }
            //Si no hi ha cap textura, tornem el color ambient
            //aquets else es simplement pel cas que es detecit la ocnfiguració de textura però o no carregi o no estigui penjada correctametn
            else
            {
                pixelColor = scene->globalAmbientLight;
            }
        }
    }

    return pixelColor;
}