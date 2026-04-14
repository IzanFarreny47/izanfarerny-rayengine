#pragma once

#include <random> // Llibreria per generar números aleatoris
#include <memory>
#include <vector>
#include <stdlib.h>
#include <iostream>

#include "Camera.hpp"

#include "GeometricObjects/Object.hpp"
#include "GeometricObjects/Sphere.hpp"
#include "GeometricObjects/Box.hpp"

#include "Lights/Light.hpp"
#include "Lights/PointLight.hpp"
#include "Lights/AreaLight.hpp"

#include "Utilities/TGs/TranslateTG.hpp"
#include "Utilities/Ray.hpp"
#include "Utilities/HitData.hpp"
#include "Utilities/Image.hpp"

#include "Materials/MaterialFactory.hpp"
#include "Shaders/ShaderFactory.hpp"


class Scene : public Hittable, public Animable
{

public:
    // Vector d'objectes continguts a l'escena
    vector<shared_ptr<Object>> objects;

    // Vector de llums contingudes la mon
    vector<shared_ptr<Light>> lights;

    // Gloabl ambient Light
    vec3 globalAmbientLight;

    // Camera
    shared_ptr<Camera> camera;
    bool boundingBoxActivated = false;
    shared_ptr<Object> scene_global_box; //Defineixo la caixa global per a calcular el hit

    Scene();
    virtual ~Scene() {};

    Scene &operator=(const Scene &other)
    {
        if (this != &other)
        { // Evitar autoassignació
            // Copiem els atributs
            this->objects = other.objects;
            this->lights = other.lights;
            this->camera = other.camera;
            this->globalAmbientLight = other.globalAmbientLight;
        }
        return *this; // Retornem *this per permetre assignacions encadenades
    }
    
    void addObject(shared_ptr<Object> obj) { objects.push_back(obj); }
    void setBoundingBoxActivated(bool b);
    vector<shared_ptr<Light>> getLights() const { return lights; };
    void addLight(shared_ptr<Light> l) { lights.push_back(l); }
    void addLightSource(vec3 pos, vec3 ambient, vec3 diffuse, vec3 specular)
    {
        if (lights.size() == 0)
        {
            auto light = make_shared<PointLight>(pos, ambient, diffuse, specular);
            lights.push_back(light);
        }
        else
        {
            lights[0]->setIa(ambient);
            lights[0]->setId(diffuse);
            lights[0]->setIs(specular);
            if (lights[0] == dynamic_pointer_cast<PointLight>(lights[0]))
            {
                dynamic_pointer_cast<PointLight>(lights[0])->setPos(pos);
            }
        }
    }
    void updateLights(const vector<PointLight> &newLights);
    
    void setGlobalAmbientLight(const vec3 &newGlobalAmbient) { globalAmbientLight = newGlobalAmbient; }

    void setCamera(shared_ptr<Camera> c) { camera = c; }

    // Inicialitzacions de l'escena
    void init();
    void generateRandomSpheres(int numSpheres);
    void generateAnimation(int numFrames);

    // TODO
    // Funcio que calcula la interseccio del raig r amb l'escena. Guarda la informacio
    // del punt d'interseccio més proper a t_min del Raig, punt que està entre t_min i t_max del Raig.
    // Retorna cert si existeix la interseccio, fals, en cas contrari. A HitData es retorna la
    // informació de la intersecció, en cas que existeixi.
    virtual bool hit(Ray &r, float tmin, float tmax, HitData &info) const override;

    // TODO
    // Funcio que calcula si el raig r interseca algun objecte de l'escena entre tmin i tmax.
    virtual bool hitAny(Ray &r, float tmin, float tmax) const override;
    
    // TODO
    // Mètode que retorna totes les interseccions que es troben al llarg del raig entre tmin i tmax
    virtual bool allHits(Ray &r, float tmin, float tmax, vector<HitData> &listHitDatas) const override;

    bool isInShadow(vec3 point, const shared_ptr<Light> &light) const;
    vec3 computeLocalLighting(Ray ray, HitData &info, bool shadowEnabled) const;

    // TODO OPTIONAL: Funcions per animar
    void update(int nframe) override;
    void aplicaTG(shared_ptr<TG> tg) override;

    void clear()
    {
        objects.clear();
        lights.clear();
    }

    float computeShadow(const HitData &hit, const Light &light) const
    {
        vec3 wi = light.directionFrom(hit.p);
        float maxDist = light.distanceFrom(hit.p);
        if (inShadow(hit.p, wi, maxDist))
        {
            return 0.0f;
        }
        return 1.0f;
    }

    vec3 computeLocalLightingFactor(Ray ray, HitData &info, bool shadowEnabled) const;
    float computeSingleShadowRay(vec3 point, vec3 L, float distToLight) const;
    /*
    float computeShadowFactor(vec3 point, const shared_ptr<Light> &light) const {
        vec3 L = light->directionFrom(point);
        float distToLight = light->distanceFrom(point);
        
        // evitem l'acne movent l'origen una mica
        vec3 shadowOrigin = point + L * 0.001f; 
        Ray shadowRay(shadowOrigin, L);

        vector<HitData> hits;
        
        //si no xoca amb res llum total 1.0
        if (!this->allHits(shadowRay, 0.001f, distToLight, hits)) {
            return 1.0f; 
        }

        // si xoca amb coses, calculem l'atenuacio
        float shadowFactor = 1.0f;

        for (size_t i = 0; i < hits.size(); ++i) {
            //mirem si l'objecte que tapa la llum es transparent
            auto transparentMat = dynamic_pointer_cast<Transparent>(hits[i].mat);
            
            if (transparentMat == nullptr) {
                // es un objecte opac, ombra total i matem el bucle
                return 0.0f; 
            }

            // si es transparent necessitem saber per on surt el raig per calcular la distancia 'd'
            if (i + 1 < hits.size()) {
                float d = hits[i+1].t - hits[i].t; // Distancia recorreguda per dins del vidre
                float d_max = transparentMat->getDMax(); // La distancia que aguanta el material
                
                // formula feta servr: T = 1.0 - (d / d_max)
                float T = 1.0f - (d / d_max);
                if (T < 0.0f) T = 0.0f; //evitem valors negatius
                
                //acumulem l'opacitat 
                shadowFactor *= T;
                
                // Si l'ombra ja es negra, parem de calcular
                if (shadowFactor <= 0.001f) {
                    return 0.0f; 
                }
                
                // saltem el següent hit perque es la sortida d'aquest mateix objecte
                i++; 
            }
        }

        return shadowFactor;
    }
    */
    //nou compute per tal de fer penombre
    float computeShadowFactor(vec3 point, const shared_ptr<Light> &light) const {
        
        auto areaLight = std::dynamic_pointer_cast<AreaLight>(light);
        
        if (areaLight != nullptr) {
            // penombres
            float totalShadow = 0.0f;
            int numRays = areaLight->getNumSamples();
            
            // llançem x rajos cap a punts aleatoris de la llum
            for (int i = 0; i < numRays; i++) {
                vec3 targetPoint = areaLight->getRandomPoint();
                vec3 L = normalize(targetPoint - point);
                float distToLight = distance(targetPoint, point);
                
                //cridem la teva lògica d'1 sol raig i ho sumem
                totalShadow += computeSingleShadowRay(point, L, distToLight);
            }
            //retornem la mitjana de llum que ha arribat 0.0 a 1.0
            return totalShadow / static_cast<float>(numRays);
            
        } else {
            // pointlight
            vec3 L = light->directionFrom(point);
            float distToLight = light->distanceFrom(point);
            
            // cridem la teva logica d'1 sol raig una unica vegada
            return computeSingleShadowRay(point, L, distToLight);
        }
    }
        
    bool inShadow(vec3 point, vec3 lightDir, float maxDist) const
    {
        Ray shadowRay(point + lightDir * 0.001f, lightDir);
        HitData tempHit;
        if (hitAny(shadowRay, 0.001f, maxDist))
        {
            return true;
        }
        return false;
    }

    void computeSceneGlobalBox();
};
