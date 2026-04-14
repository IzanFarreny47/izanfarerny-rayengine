#pragma once

#include <string>
#include <memory>
#include <nlohmann/json.hpp>

#include "Materials/Material.hpp"
#include "Materials/Lambertian.hpp"
#include "Materials/Metal.hpp"
#include "Materials/Transparent.hpp"

using namespace std;
using nlohmann::json;

class MaterialFactory
{
    MaterialFactory() {};

public:
    typedef enum MATERIAL_TYPES
    {
        LAMBERTIAN,
        METAL,
        TRANSPARENT,
        MATERIALTEXTURA,
    } MATERIAL_TYPES;

    static MaterialFactory &getInstance()
    {
        static MaterialFactory instance;
        return instance;
    }

    shared_ptr<Material> createMaterial(MATERIAL_TYPES t);
    shared_ptr<Material> createMaterial(vec3 a, vec3 d, vec3 s, float beta, float opacity, MATERIAL_TYPES t);
    shared_ptr<Material> createMaterial(const nlohmann::json &j, MATERIAL_TYPES t);

    MATERIAL_TYPES getIndexType(shared_ptr<Material> o);
    MATERIAL_TYPES getIndexType(const std::string &s);
};
