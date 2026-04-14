#include "Shaders/ShaderFactory.hpp"
#include "Shaders/DiffuseShader.hpp" // Aquetsa lini ans si haurai de fer fala pero aixo funicona de moemnt
#include "Shaders/BlinnPhongShader.hpp"
#include "Shaders/TextureShader.hpp"
#include "Shaders/ToonShader.hpp"
#include "Utilities/Image.hpp"
#include <filesystem>

shared_ptr<Shader> ShaderFactory::createShader(SHADER_TYPES t)
{
    shared_ptr<Shader> s;
    switch (t)
    {
    case COLOR:
        s = make_shared<ColorShader>();
        break;
    case NORMAL:
        s = make_shared<NormalShading>();
        break;
    case DIFFUSE:
        s = make_shared<DiffuseShader>();
        break;
    
    case BLINNPHONG:
        s = make_shared<BlinnPhongShader>();
        break;

    case TEXTURE:
        s = make_shared<TextureShader>();
        break;

    case TOON:
        s = make_shared<ToonShader>();
        break;

    default:
        break;
    }
    return s;
}

shared_ptr<Shader> ShaderFactory::createShader(vec3 ka, vec3 kd, vec3 ks, float shininess, SHADER_TYPES t)
{
    shared_ptr<Shader> s;
    switch (t)
    {
    case COLOR:
        s = make_shared<ColorShader>(kd);
        break;
    case NORMAL:
        s = make_shared<NormalShading>(ka);
        break;

    case DIFFUSE:
        // Instanciamos y le pasamos el color difuso. 
        // Dependiendo de cómo hayas hecho el constructor en DiffuseShader.hpp:
        s = make_shared<DiffuseShader>(); 
        s->setDiffuse(kd); // Guardamos el rojo en el shader
        break;
    case BLINNPHONG:
        s = make_shared<BlinnPhongShader>();
        s->setAmbient(ka);
        s->setDiffuse(kd);
        s->setSpecular(ks);
        s->setShininess(shininess);
        break;

    case TEXTURE:
        s = make_shared<TextureShader>();
        break;
    
    case TOON:
        //No hauriem de tenir problemes tot i que no ho faci servir
        s = make_shared<ToonShader>();
        s->setAmbient(ka);
        s->setDiffuse(kd);
        s->setSpecular(ks);
        s->setShininess(shininess);
        break;

    default:
        break;
    }
    return s;
}

shared_ptr<Shader> ShaderFactory::createShader(const nlohmann::json &j, SHADER_TYPES t)
{
    if (t == TEXTURE) {
        // Obtenim la ruta del fitxer de textura del camp "texture" del JSON (igual que a MaterialFactory)
        if (!j.contains("texture") || !j["texture"].is_string()) {
            return make_shared<TextureShader>(); // sense imatge si no hi ha camp "texture"
        }
        std::filesystem::path path(j["texture"].get<std::string>());
        if (path.is_relative()) {
            path = (std::filesystem::path(RESOURCES_DIR) / path).lexically_normal();
        }
        // Carreguem la imatge i creem el TextureShader amb ella
        auto img = make_shared<Image>(path.string().c_str());
        return make_shared<TextureShader>(img);
    }
    // Per tots els altres tipus, delegem al mètode sense JSON (UV no és necessari)
    return createShader(t);
}

ShaderFactory::SHADER_TYPES ShaderFactory::getIndexType(shared_ptr<Shader> s)
{
    if (dynamic_pointer_cast<ColorShader>(s) != nullptr)
    {
        return SHADER_TYPES::COLOR;
    }
    if (dynamic_pointer_cast<NormalShading>(s) != nullptr)
    {
        return SHADER_TYPES::NORMAL;
    }
    return SHADER_TYPES::COLOR;
}

ShaderFactory::SHADER_TYPES ShaderFactory::getIndexType(const std::string &s)
{
    if (s == "NORMAL")
    {
        return SHADER_TYPES::NORMAL;
    }
    if (s == "COLOR")
    {
        return SHADER_TYPES::COLOR;
    }
    if (s == "DIFFUSE")
    {
        return SHADER_TYPES::DIFFUSE;
    }
    if (s == "DEPTH")
    {
        return SHADER_TYPES::DEPTH;
    }
    if (s == "TOON")
    {
        return SHADER_TYPES::TOON;
    }
    if (s == "GOURAUD")
    {
        return SHADER_TYPES::GOURAUD;
    }
    if (s == "PHONG")
    {
        return SHADER_TYPES::PHONG;
    }
    if (s == "BLINNPHONG")
    {
        return SHADER_TYPES::BLINNPHONG;
    }
    if (s == "TEXTURE")
    {
        return SHADER_TYPES::TEXTURE;
    }
    return SHADER_TYPES::NORMAL;
}