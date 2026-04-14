#pragma once

#include <memory>
#include <string>
#include <nlohmann/json.hpp>

#include "Shaders/NormalShader.hpp"
#include "Shaders/ColorShader.hpp"
#include "Shaders/Shader.hpp"

using namespace std;
using nlohmann::json;

class ShaderFactory
{
    ShaderFactory() {};

public:
    typedef enum SHADER_TYPES
    {
        COLOR,
        NORMAL,
        DIFFUSE,
        TOON,
        DEPTH,
        GOURAUD,
        PHONG,
        BLINNPHONG,
        TEXTURE,
    } SHADER_TYPES;

    static ShaderFactory &getInstance()
    {
        static ShaderFactory instance;
        return instance;
    }

    shared_ptr<Shader> createShader(SHADER_TYPES t);
    shared_ptr<Shader> createShader(vec3 ka, vec3 kd, vec3 ks, float shininess, SHADER_TYPES t);
    shared_ptr<Shader> createShader(const nlohmann::json &j, SHADER_TYPES t);

    SHADER_TYPES getIndexType(shared_ptr<Shader> o);
    SHADER_TYPES getIndexType(const std::string &s);
};
