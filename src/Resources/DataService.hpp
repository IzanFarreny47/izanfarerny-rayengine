#pragma once

#include <stdexcept>
#include <fstream>
#include <string>
#include <iostream>
#include <unordered_set>
#include <vector>
#include <filesystem>

#include <nlohmann/json.hpp>

// Configuration classes
#include "Scene/Scene.hpp"
#include "Setup.hpp"

// Base classes
#include "Renders/Integrators/Integrator.hpp"
#include "Scene/Materials/Material.hpp"
#include "Scene/Lights/Light.hpp"
#include "Scene/GeometricObjects/Object.hpp"
#include "Scene/Camera.hpp"
#include "Scene/Shaders/Shader.hpp"

// Factories
#include "Renders/Integrators/IntegratorFactory.hpp"
#include "Scene/Shaders/ShaderFactory.hpp"
#include "Scene/Materials/MaterialFactory.hpp"
#include "Scene/Lights/LightFactory.hpp"
#include "GeometricObjects/ObjectFactory.hpp"

using namespace std;
using nlohmann::json;

class DataService
{
protected:
    std::unordered_set<std::string> allowedIntegratorTypes = {"PATHTRACING", "RAYTRACING", "RAYCASTING", "RAYMARCHING"};
    std::unordered_set<std::string> allowedIntegratorMethods = {"ONLINE", "ANIMATION"};
    std::unordered_set<std::string> allowedBackgroundTypes = {"COLOR", "TEXTURE"};
    std::unordered_set<std::string> allowedShaderTypes = {"COLOR", "NORMAL", "DIFFUSE", "DEPTH", "TOON", "GOURAUD", "PHONG", "BLINNPHONG", "TEXTURE"};
    std::unordered_set<std::string> allowedMaterialTypes = {"LAMBERTIAN", "METAL", "TRANSPARENT", "MATERIALTEXTURA"};
    std::unordered_set<std::string> allowedObjectTypes = {"SPHERE", "PLANE", "BOX", "TRIANGLE", "MESH"};
    std::unordered_set<std::string> allowedLightTypes = {"POINTLIGHT", "DIRECTIONALLIGHT", "SPOTLIGHT", "AREALIGHT"};

    DataService() {};

public:
    DataService(DataService &other) = delete;
    void operator=(const DataService &) = delete;

    static DataService &getInstance()
    {
        static DataService instance;
        return instance;
    }

    void loadFromFile(const std::string &filePath, Scene &scene, Setup &setup);

private:
    // Llegeix el contingut del fitxer i el retorna com a string
    const nlohmann::json parseContent(const std::string &filePath);

    // Validation functions

    // Llança una excepció si el contingut no és vàlid segons les regles definides
    void validateContent(const nlohmann::json &j);

    void validateType(
        const nlohmann::json &j,
        const std::string &field,
        const nlohmann::json::value_t &expectedType);

    std::unordered_set<std::string> validateArray(
        const nlohmann::json &j,
        const std::string &section,
        const std::string &idField,
        const vector<std::string> requiredFields,
        const std::unordered_map<std::string, std::unordered_set<std::string>> &requiredFieldsWithAllowedValues);

    void validateRequiredFields(
        const nlohmann::json &j,
        const std::vector<std::string> &requiredFields);

    void validateAllowedValues(
        const nlohmann::json &j,
        const std::unordered_map<std::string, std::unordered_set<std::string>> &requiredFieldsWithAllowedValues);

    // Load functions
    shared_ptr<IntegratorSetup> loadIntegratorSetup(const nlohmann::json &j);

    const vector<shared_ptr<Object>> loadObjects(const nlohmann::json &jo, const nlohmann::json &jm);

    shared_ptr<Camera> loadCameraConfig(const nlohmann::json &j);

    const vec3 loadGlobalAmbientLight(const nlohmann::json &j);
    const vector<shared_ptr<Light>> loadLights(const nlohmann::json &j);
};
