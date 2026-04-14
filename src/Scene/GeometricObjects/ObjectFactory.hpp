#pragma once

#include <string>
#include <nlohmann/json.hpp>

#include "Scene/GeometricObjects/Object.hpp"
#include "Scene/GeometricObjects/Sphere.hpp"
#include "Scene/GeometricObjects/Plane.hpp"
#include "Scene/GeometricObjects/Mesh.hpp"
#include "Scene/GeometricObjects/Box.hpp"
#include "GeometricObjects/Triangle.hpp"

using namespace std;
using nlohmann::json;

class ObjectFactory
{
    ObjectFactory() {};

public:
    typedef enum
    {
        SPHERE,
        PLANE,
        BOX,
        TRIANGLE,
        MESH
    } OBJECT_TYPES;

    static ObjectFactory &getInstance()
    {
        static ObjectFactory instance;
        return instance;
    }

    shared_ptr<Object> createObject(OBJECT_TYPES t);
    shared_ptr<Object> createObject(const nlohmann::json &j, OBJECT_TYPES t);

    OBJECT_TYPES getIndexType(shared_ptr<Object> o);
    OBJECT_TYPES getIndexType(const std::string &s);
};
