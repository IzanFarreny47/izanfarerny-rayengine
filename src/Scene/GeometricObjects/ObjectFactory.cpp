#include "GeometricObjects/ObjectFactory.hpp"
#include "GeometricObjects/Triangle.hpp"

// TODO Fase 1: Crea objectes de més tipus
// Trobaràs l'enumeració d'OBJECT_TYPES en el fitxer FactoryObject.hh
shared_ptr<Object> ObjectFactory::createObject(OBJECT_TYPES t)
{
    shared_ptr<Object> o;
    switch (t)
    {
    case SPHERE:
        o = make_shared<Sphere>();
        break;
    case PLANE:
        o = make_shared<Plane>();
        break;
    case TRIANGLE:
        o = make_shared<Triangle>();
        break;
    case MESH:
        o = make_shared<Mesh>();
        break;
    case BOX:
        o = make_shared<Box>();
        break;
    default:
        break;
    }

    return o;
}

shared_ptr<Object> ObjectFactory::createObject(const nlohmann::json &j, OBJECT_TYPES t)
{
    shared_ptr<Object> o;
    switch (t)
    {
    case SPHERE:
    {
        if (!j.contains("center") ||
            !j.contains("radius") ||

            !j["center"].is_array() ||
            j["center"].size() != 3 ||

            !j["radius"].is_number())
        {
            throw std::invalid_argument("JSON object does not contain required fields for Sphere");
        }

        vec3 cen(
            j["center"][0].get<float>(),
            j["center"][1].get<float>(),
            j["center"][2].get<float>());

        float r = j["radius"].get<float>();

        o = make_shared<Sphere>(cen, r);
        break;
    }
    case PLANE:
    {
        if (!j.contains("point") ||
            !j.contains("normal") ||

            !j["point"].is_array() ||
            j["point"].size() != 3 ||

            !j["normal"].is_array() ||
            j["normal"].size() != 3)
        {
            throw std::invalid_argument("JSON object does not contain valid fields for Plane");
        }

        vec3 point(
            j["point"][0].get<float>(),
            j["point"][1].get<float>(),
            j["point"][2].get<float>());

        vec3 normal(
            j["normal"][0].get<float>(),
            j["normal"][1].get<float>(),
            j["normal"][2].get<float>());

        o = make_shared<Plane>(point, normal);
        break;
    }
    case MESH:
    {
        if (!j.contains("file") || !j["file"].is_string())
        {
            throw std::invalid_argument("JSON object does not contain valid fields for Mesh");
        }

        std::filesystem::path path(j["file"].get<std::string>());
        // Only if the path is relative
        if (path.is_relative())
        {
            path = (std::filesystem::path(RESOURCES_DIR) / path).lexically_normal();
            std::cout << "path mesh: " << path.string() << std::endl; // DEBUG
        }
        std::string utf8 = path.string();
        o = make_shared<Mesh>(utf8);
        break;
    }
    case TRIANGLE:
    { //Bàsicament estem definint l'estructura del tres vectors x y z que compondran el mesh triangular
        if (!j.contains("v0") ||
            !j.contains("v1") ||
            !j.contains("v2") ||
            !j["v0"].is_array() ||
            j["v0"].size() != 3 ||
            !j["v1"].is_array() ||
            j["v1"].size() != 3 ||
            !j["v2"].is_array() ||
            j["v2"].size() != 3)
        {
            throw std::invalid_argument("JSON object does not contain required fields for Triangle");
        }

        vec3 v0(
            j["v0"][0].get<float>(),
            j["v0"][1].get<float>(),
            j["v0"][2].get<float>());

        vec3 v1(
            j["v1"][0].get<float>(),
            j["v1"][1].get<float>(),
            j["v1"][2].get<float>());

        vec3 v2(
            j["v2"][0].get<float>(),
            j["v2"][1].get<float>(),
            j["v2"][2].get<float>());

        o = make_shared<Triangle>(v0, v1, v2);
        break;
    }
    //REPASSAR
    case BOX:
    {
        //AVANS FEIA SERVIR MIN I MAX ARA PMIN I PMAX PER LESCENA DE BOX WITH MATERIAL
        //aixi funciona
        if (!j.contains("pmin") ||
            !j.contains("pmax") ||
            !j["pmin"].is_array() ||
            j["pmin"].size() != 3 ||
            !j["pmax"].is_array() ||
            j["pmax"].size() != 3)
        {
            throw std::invalid_argument("JSON object does not contain required fields for Box");
        }

        vec3 box_min(
            j["pmin"][0].get<float>(),
            j["pmin"][1].get<float>(),
            j["pmin"][2].get<float>());

        vec3 box_max(
            j["pmax"][0].get<float>(),
            j["pmax"][1].get<float>(),
            j["pmax"][2].get<float>());

        o = make_shared<Box>(box_min, box_max);
        break;
    }

    default:
        break;
    }
    return o;
}

ObjectFactory::OBJECT_TYPES ObjectFactory::getIndexType(shared_ptr<Object> o)
{
    if (dynamic_pointer_cast<Sphere>(o) != nullptr)
    {
        return OBJECT_TYPES::SPHERE;
    }
    else if (dynamic_pointer_cast<Plane>(o) != nullptr)
    {
        return OBJECT_TYPES::PLANE;
    }
    else if (dynamic_pointer_cast<Triangle>(o) != nullptr)
    {
        return OBJECT_TYPES::TRIANGLE;
    }
    else if (dynamic_pointer_cast<Mesh>(o) != nullptr)
    {
        return OBJECT_TYPES::MESH;
    }
    else if (dynamic_pointer_cast<Box>(o) != nullptr)
    {
        return OBJECT_TYPES::BOX;
    }
    return OBJECT_TYPES::SPHERE;
}

ObjectFactory::OBJECT_TYPES ObjectFactory::getIndexType(const std::string &s)
{
    if (s == "SPHERE")
    {
        return OBJECT_TYPES::SPHERE;
    }
    else if (s == "PLANE")
    {
        return OBJECT_TYPES::PLANE;
    }
    else if (s == "BOX")
    {
        return OBJECT_TYPES::BOX;
    }
    else if (s == "TRIANGLE")
    {
        return OBJECT_TYPES::TRIANGLE;
    }
    else if (s == "MESH")
    {
        return OBJECT_TYPES::MESH;
    }
    return OBJECT_TYPES::SPHERE;
}
