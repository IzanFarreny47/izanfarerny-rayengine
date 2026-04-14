#include "Lights/LightFactory.hpp"

//! createLight
//! TODO: Fase 2: Incloure els diferents tipus de llum
shared_ptr<Light> LightFactory::createLight(LIGHT_TYPES t)
{
    shared_ptr<Light> l;
    switch (t)
    {
    case POINTLIGHT:
        l = make_shared<PointLight>();
        break;
    case AREALIGHT:
        l = make_shared<AreaLight>();
        break;
    default:
        break;
    }
    return l;
}
shared_ptr<Light> LightFactory::createLight(vec3 posicio, vec3 Ia, vec3 Id, vec3 Is, float a, float b, float c, vec3 u, vec3 v, float w, float h, int samples, LIGHT_TYPES t)
{
    shared_ptr<Light> l;
    switch (t)
    {
    case AREALIGHT:
        l = make_shared<AreaLight>(posicio, Ia, Id, Is, a, b, c, u, v, w, h, samples);
        break;
    default:
        
        break;
    }
    return l;
}
shared_ptr<Light> LightFactory::createLight(vec3 posicio, vec3 Ia, vec3 Id, vec3 Is, float a, float b, float c, LIGHT_TYPES t)
{
    shared_ptr<Light> l;
    switch (t)
    {
    case POINTLIGHT:
        l = make_shared<PointLight>(posicio, Ia, Id, Is, a, b, c);
        break;
    default:
        break;
    }
    return l;
}

shared_ptr<Light> LightFactory::createLight(const nlohmann::json &j, LIGHT_TYPES t)
{
    shared_ptr<Light> l;
    switch (t)
    {
    case POINTLIGHT:
    {
        if (!j.contains("position") ||
            !j.contains("Ia") ||
            !j.contains("Id") ||
            !j.contains("Is") ||
            !j.contains("a") ||
            !j.contains("b") ||
            !j.contains("c") ||

            !j["position"].is_array() ||
            j["position"].size() != 3 ||

            !j["Ia"].is_array() ||
            j["Ia"].size() != 3 ||

            !j["Id"].is_array() ||
            j["Id"].size() != 3 ||

            !j["Is"].is_array() ||
            j["Is"].size() != 3 ||

            !j["a"].is_number() ||
            !j["b"].is_number() ||
            !j["c"].is_number())
        {
            throw std::invalid_argument("JSON object does not contain valid fields for PointLight");
        }

        vec3 position(
            j["position"][0].get<float>(),
            j["position"][1].get<float>(),
            j["position"][2].get<float>());

        vec3 Ia(
            j["Ia"][0].get<float>(),
            j["Ia"][1].get<float>(),
            j["Ia"][2].get<float>());

        vec3 Id(
            j["Id"][0].get<float>(),
            j["Id"][1].get<float>(),
            j["Id"][2].get<float>());

        vec3 Is(
            j["Is"][0].get<float>(),
            j["Is"][1].get<float>(),
            j["Is"][2].get<float>());

        float a = j["a"].get<float>();
        float b = j["b"].get<float>();
        float c = j["c"].get<float>();

        l = make_shared<PointLight>(position, Ia, Id, Is, a, b, c);
        break;
    }case AREALIGHT:
    {
        
        if (!j.contains("position") || !j.contains("Ia") || !j.contains("Id") || 
            !j.contains("Is") || !j.contains("a") || !j.contains("b") || !j.contains("c") ||
            !j.contains("u") || !j.contains("v") || !j.contains("width") || 
            !j.contains("height") || !j.contains("samples"))
        {
            throw std::invalid_argument("JSON object does not contain valid fields for AreaLight");
        }

        vec3 position(j["position"][0].get<float>(), j["position"][1].get<float>(), j["position"][2].get<float>());
        vec3 Ia(j["Ia"][0].get<float>(), j["Ia"][1].get<float>(), j["Ia"][2].get<float>());
        vec3 Id(j["Id"][0].get<float>(), j["Id"][1].get<float>(), j["Id"][2].get<float>());
        vec3 Is(j["Is"][0].get<float>(), j["Is"][1].get<float>(), j["Is"][2].get<float>());

        float a = j["a"].get<float>();
        float b = j["b"].get<float>();
        float c = j["c"].get<float>();

        vec3 u(j["u"][0].get<float>(), j["u"][1].get<float>(), j["u"][2].get<float>());
        vec3 v(j["v"][0].get<float>(), j["v"][1].get<float>(), j["v"][2].get<float>());
        float width = j["width"].get<float>();
        float height = j["height"].get<float>();
        int samples = j["samples"].get<int>();

        l = make_shared<AreaLight>(position, Ia, Id, Is, a, b, c, u, v, width, height, samples);
        break;
    }
    default:
        // TO DO Fitxa 2: Cal implementar la creació de llum a partir d'un objecte JSON per a cada tipus de llum. 
        // Cal validar que el JSON conté els camps necessaris per a cada tipus de llum i que aquests camps són del tipus correcte. 
        // En cas contrari, es pot llençar una excepció o retornar un punter nul.
        break;
    }
    return l;
}

LightFactory::LIGHT_TYPES LightFactory::getIndexType(shared_ptr<Light> o)
{
    if (dynamic_pointer_cast<PointLight>(o) != nullptr)
    {
        return LIGHT_TYPES::POINTLIGHT;
    }
    if (dynamic_pointer_cast<AreaLight>(o) != nullptr)
    {
        return LIGHT_TYPES::AREALIGHT;
    }
    return LIGHT_TYPES::POINTLIGHT;
}

LightFactory::LIGHT_TYPES LightFactory::getIndexType(const std::string &s)
{
    if (s == "POINTLIGHT")
    {
        return LIGHT_TYPES::POINTLIGHT;
    }
    if (s == "DIRECTIONALLIGHT")
    {
        return LIGHT_TYPES::DIRECTIONALLIGHT;
    }
    if (s == "SPOTLIGHT")
    {
        return LIGHT_TYPES::SPOTLIGHT;
    }
    if (s == "AREALIGHT")
    {
        return LIGHT_TYPES::AREALIGHT;
    }
    return LIGHT_TYPES::POINTLIGHT;
}
