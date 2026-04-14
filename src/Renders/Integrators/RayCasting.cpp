#include "RayCasting.hpp"
#include <glm/gtc/constants.hpp>
glm::vec3 RayCasting::trace(Ray ray, const std::shared_ptr<Scene> scene, const shared_ptr<IntegratorSetup> config) const
{
    // Implementació del traçador de rajos primaris
    // TODO: Cal implementar el codi per tenir en compte les interseccions del raig amb l'escena i
    // retornar el color associat al punt d'intersecció.
    // Fixeu-vos que teniu com atribut de la classe l'escena i el setup de configuració.
    // Per ara, es retorna un color depenent de la direcció del raig
    HitData info; //estem reant la variable que hit podra obtenir la info de l'objecte amb qui fa hit
    
    if (scene->hit(ray, ray.tmin, ray.tmax, info)){
        auto shader = info.mat->getShader(); 

        if(shader){
            glm::vec3 finalColor(0.0f);

            //iterem i sumem totes les llums amb un maxim de 1.0f
            //finalColor += scene->globalAmbientLight * info.mat->getAmbient();
            for(const auto& light : scene->lights) {
                //PAS 3 de la fitxa 2
                bool isShadow = false;

                if (config->shadowEnabled) {
                    isShadow = scene->isInShadow(info.p, light);
                }

                if (!isShadow) {
                    //Durant un mometn ens tornava un color completament vermell
                    //Hem vist que era perquè faltava passar la info uv.
                    //sino li passes sempre es la info de 0.0, per aixo era vermell
                    finalColor += shader->computeLocalModel(ray, info.p, info.normal, light, info.uv);
                } else {
                    finalColor += shader->computeLocalModel(ray, info.p, info.normal, light, info.uv) * 0.5f;
                }
                
            }
            
            //si hi ha moltes llums no passi de 1.0f
            return glm::clamp(finalColor, 0.0f, 1.0f);
        }
        return info.mat->getDiffuse(); 
    }


    glm::vec3 pixelColor(0.0f);
    vec3 ray2 = normalize(ray.direction);
    pixelColor = 0.5f * vec3(ray2.x + 1, ray2.y + 1, ray2.z + 1);

    //Aquest es el cas on no entra a la condició de hit
    //de manera que el raig ha anat a tocar el fons no l'objecte
    if (config->backgroundEnabled)
    {   
        //Aquest és el cas que sigui color de fons 
        if (config->backgroundType == 0)
        {
            float bgc = 0.5f * (ray2.y + 1.0f);
            bgc = std::clamp(bgc, 0.0f, 1.0f);
            pixelColor = config->backgroundColorBottom * (1.0f - bgc) + config->backgroundColorTop * bgc;
        }
        //Aquest el cas que sigui un atextura de fons
        else if (config->backgroundImage != nullptr)
        {
            float pi = glm::pi<float>();
            float u = 0.5f + (std::atan2(ray2.z, ray2.x) / (2.0f * pi));
            float v = 0.5f + (std::asin(ray2.y) / pi);
            glm::vec2 coordenadesUV(u, v);
            pixelColor = config->backgroundImage->getPixelColor(coordenadesUV);
        }
        else{
            pixelColor = scene->globalAmbientLight;
        }
    }
    return pixelColor;
}
