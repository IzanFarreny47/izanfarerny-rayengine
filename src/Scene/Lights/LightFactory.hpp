#pragma once

#include <string>
#include <nlohmann/json.hpp>

#include "Light.hpp"
#include "PointLight.hpp"
#include "AreaLight.hpp"
using namespace std;
using nlohmann::json;

class LightFactory
{
    LightFactory() {};

public:
    typedef enum
    {
        POINTLIGHT,
        DIRECTIONALLIGHT,
        SPOTLIGHT,
        AREALIGHT
    } LIGHT_TYPES;

    static LightFactory &getInstance()
    {
        static LightFactory instance;
        return instance;
    }
    shared_ptr<Light> createLight(LIGHT_TYPES t);
    shared_ptr<Light> createLight(vec3 posicio, vec3 Ia, vec3 Id, vec3 Is, float a, float b, float c, LIGHT_TYPES t);
    shared_ptr<Light> createLight(vec3 posicio, vec3 Ia, vec3 Id, vec3 Is, float a, float b, float c, vec3 u, vec3 v, float w, float h, int samples, LIGHT_TYPES t);
    shared_ptr<Light> createLight(const nlohmann::json &j, LIGHT_TYPES t);

    LIGHT_TYPES getIndexType(shared_ptr<Light> o);
    LIGHT_TYPES getIndexType(const std::string &s);
};
