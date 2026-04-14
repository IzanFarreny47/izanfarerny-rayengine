#include "Resources/DataService.hpp"

void DataService::loadFromFile(const std::string &filePath, Scene &scene, Setup &setup)
{
    nlohmann::json j = parseContent(filePath);

    // 0 - FAIL FAST
    validateContent(j);

    // 1 - load the viewport configuration
    int viewportWidth = j["viewportWidth"].get<int>();
    int viewportHeight = j["viewportHeight"].get<int>();

    // 2 - Load camera configuration
    std::shared_ptr<Camera> camera = (j.contains("camera")) ? loadCameraConfig(j["camera"]) : make_shared<Camera>(); // default camera configuration, in case the camera field is not present in the JSON file.

    // 3 - Load integrator configuration
    std::string selectedIntegrator = (j.contains("integrator")) ? j["integrator"]["type"].get<std::string>() : "PATHTRACING";
    std::shared_ptr<IntegratorSetup> integratorSetup = (j.contains("integrator")) ? loadIntegratorSetup(j["integrator"]) : make_shared<IntegratorSetup>(); // default integrator configuration, in case the integrator field is not present in the JSON file.

    // 4 - Load the scene configuration: integrator, shaders, materials, objects, camera and lighting
    vector<shared_ptr<Object>> loadedObjects = (j.contains("objects")) ? loadObjects(j["objects"], j["materials"]) : vector<shared_ptr<Object>>(); // default empty scene, in case the objects field is not present in the JSON file.

    // 5 - Load lighting configuration
    vec3 globalAmbientLight = (j.contains("lighting")) ? loadGlobalAmbientLight(j["lighting"]) : vec3(0.0f, 0.0f, 0.0f);         // default global ambient light, in case the lighting field is not present in the JSON file.
    vector<shared_ptr<Light>> loadedLights = (j.contains("lighting")) ? loadLights(j["lighting"]) : vector<shared_ptr<Light>>(); // default empty lights, in case the lighting field is not present in the JSON file.

    // All the data has been loaded and validated, we can now set up the scene and the renderer configuration.
    scene.clear();

    setup.viewportWidth = viewportWidth;
    setup.viewportHeight = viewportHeight;

    setup.camera = camera;

    setup.globalAmbientLight = globalAmbientLight;
    for (const auto &light : loadedLights)
    {
        scene.addLight(light);
    }

    setup.selectedIntegrator = selectedIntegrator;
    setup.integratorSetup = integratorSetup;

    for (const auto &obj : loadedObjects)
    {
        scene.addObject(obj);
    }
}

const nlohmann::json DataService::parseContent(const std::string &filePath)
{
    nlohmann::json j;
    std::ifstream in(filePath);

    if (!in)
    {
        throw std::runtime_error(std::string(__FILE__) + __FUNCTION__ + ": " + " Cannot open file: " + filePath);
    }

    try
    {
        in >> j;
    }
    catch (const nlohmann::json::parse_error &e)
    {
        throw std::runtime_error(std::string(__FILE__) + __FUNCTION__ + ": " + " Cannot parse JSON file: " + filePath + ", error: " + e.what());
    }

    if (!j.is_object())
    {
        throw std::runtime_error(std::string(__FILE__) + __FUNCTION__ + ": " + " Loaded JSON is not an object - from file: " + filePath);
    }
    return j;
}

// Validation functions

void DataService::validateContent(const nlohmann::json &j)
{
    validateType(j, "viewportWidth", nlohmann::json::value_t::number_unsigned);
    validateType(j, "viewportHeight", nlohmann::json::value_t::number_unsigned);

    // Only if integrator field is present. Validate the integrator configuration.
    if (j.contains("integrator"))
    {
        validateType(j, "integrator", nlohmann::json::value_t::object);
        validateAllowedValues(j["integrator"], {{"type", allowedIntegratorTypes}});
        validateAllowedValues(j["integrator"], {{"method", allowedIntegratorMethods}});

        if (j["integrator"].contains("backgroundEnabled") && j["integrator"]["backgroundEnabled"].get<bool>())
        {
            validateAllowedValues(j["integrator"], {{"backgroundType", allowedBackgroundTypes}});
            if (j["integrator"]["backgroundType"] == "COLOR")
            {
                validateType(j["integrator"], "backgroundColorTop", nlohmann::json::value_t::array);
                validateType(j["integrator"], "backgroundColorBottom", nlohmann::json::value_t::array);
            }
            else if (j["integrator"]["backgroundType"] == "TEXTURE")
            {
                validateType(j["integrator"], "backgroundImage", nlohmann::json::value_t::string);
            }
        }
    }

    // Only if objects field is present. Validate the shaders, materials and obejcts arrays.
    if (j.contains("objects"))
    {
        std::unordered_set<std::string> materialNames = validateArray(
            j, "materials", "name", {"type", "shaderType"},
            {{"type", allowedMaterialTypes},
             {"shaderType", allowedShaderTypes}});

        std::unordered_set<std::string> objectNames = validateArray(
            j, "objects", "name", {"type"},
            {{"type", allowedObjectTypes},
             {"material", materialNames}});
    }

    // Only if camera field is present. Validate the camera configuration.
    if (j.contains("camera"))
    {
        validateType(j, "camera", nlohmann::json::value_t::object);

        validateType(j["camera"], "lookFrom", nlohmann::json::value_t::array);
        validateType(j["camera"], "lookAt", nlohmann::json::value_t::array);
        validateType(j["camera"], "vup", nlohmann::json::value_t::array);

        // lookFrom, lookAt and vup arrays must have 3 elements
        if (j["camera"]["lookFrom"].size() != 3 ||
            j["camera"]["lookAt"].size() != 3 ||
            j["camera"]["vup"].size() != 3)
        {
            throw std::runtime_error(std::string(__FILE__) + __FUNCTION__ + ": " + " Camera 'lookFrom', 'lookAt' and 'vup' fields must be arrays of 3 elements");
        }

        validateType(j["camera"], "vfov", nlohmann::json::value_t::number_float);

        validateType(j["camera"], "znear", nlohmann::json::value_t::number_float);
        validateType(j["camera"], "zfar", nlohmann::json::value_t::number_float);

        validateType(j["camera"], "aspectRatio", nlohmann::json::value_t::number_float);
        validateType(j["camera"], "pixelsX", nlohmann::json::value_t::number_unsigned);
    }

    // Only if lighting field is present. Validate the globalAmbientLight and lights fields.
    if (j.contains("lighting"))
    {
        validateType(j, "lighting", nlohmann::json::value_t::object);
        validateType(j["lighting"], "globalAmbientLight", nlohmann::json::value_t::array);
        // globalAmbientLight array must have 3 elements
        if (j["lighting"]["globalAmbientLight"].size() != 3)
        {
            throw std::runtime_error(std::string(__FILE__) + __FUNCTION__ + ": " + " 'globalAmbientLight' field must be an array of 3 elements");
        }

        validateArray(j["lighting"], "lights", "name", {"type"},
                      {{"type", allowedLightTypes}});
    }
}

void DataService::validateRequiredFields(
    const nlohmann::json &j,
    const std::vector<std::string> &requiredFields)
{
    for (const auto &field : requiredFields)
    {
        if (!j.contains(field))
        {
            throw std::runtime_error(std::string(__FILE__) + __FUNCTION__ + ": " + " Missing '" + field + "' field");
        }
    }
}

void DataService::validateType(
    const nlohmann::json &j,
    const std::string &field,
    const nlohmann::json::value_t &expectedType)
{
    validateRequiredFields(j, {field});
    if (j[field].type() != expectedType)
    {
        throw std::runtime_error(std::string(__FILE__) + __FUNCTION__ + ": " + " Field '" + field + "' has invalid type. Expected: " + j.type_name() + ", got: " + j[field].type_name());
    }
}

void DataService::validateAllowedValues(
    const nlohmann::json &j,
    const std::unordered_map<std::string, std::unordered_set<std::string>> &requiredFieldsWithAllowedValues)
{
    for (const auto &[field, allowed_values] : requiredFieldsWithAllowedValues)
    {
        validateType(j, field, nlohmann::json::value_t::string);

        std::string value = j[field];
        if (allowed_values.find(value) == allowed_values.end())
        {
            throw std::runtime_error(std::string(__FILE__) + __FUNCTION__ + ": " + " Invalid value: " + value + " for field '" + field + "'");
        }
    }
}

std::unordered_set<std::string> DataService::validateArray(
    const nlohmann::json &j,
    const std::string &section,
    const std::string &idField,
    const vector<std::string> requiredFields,
    const std::unordered_map<std::string, std::unordered_set<std::string>> &requiredFieldsWithAllowedValues)
{
    std::unordered_set<std::string> names;

    validateType(j, section, nlohmann::json::value_t::array);
    for (const auto &item : j[section])
    {
        validateType(item, idField, nlohmann::json::value_t::string);

        auto [it, inserted] = names.insert(item[idField]);
        if (!inserted)
        {
            throw std::runtime_error(std::string(__FILE__) + __FUNCTION__ + ": " + " Duplicate '" + idField + "' field in '" + section + "' section");
        }

        validateRequiredFields(item, requiredFields);

        validateAllowedValues(item, requiredFieldsWithAllowedValues);
    }

    return names;
}

// Load functions

shared_ptr<IntegratorSetup> DataService::loadIntegratorSetup(const nlohmann::json &j)
{
    shared_ptr<IntegratorSetup> integratorSetup = make_shared<IntegratorSetup>();

    if (j.contains("method"))
    {
        integratorSetup->method = j["method"] == "ONLINE" ? IntegratorSetup::ONLINE : IntegratorSetup::ANIMATION;
    }

    if (j.contains("shadowEnabled"))
    {
        integratorSetup->shadowEnabled = j["shadowEnabled"].get<bool>();
    }

    if (j.contains("maxDepth"))
    {
        integratorSetup->maxDepth = j["maxDepth"].get<int>();
    }

    if (j.contains("raysPerPixel"))
    {
        integratorSetup->raysPerPixel = j["raysPerPixel"].get<int>();
    }

    if (j.contains("boundingBoxActivated"))
    {
        integratorSetup->boundingBoxActivated = j["boundingBoxActivated"].get<bool>();
    }

    if (j.contains("backgroundEnabled"))
    {
        integratorSetup->backgroundEnabled = j["backgroundEnabled"].get<bool>();
    }

    if (j.contains("backgroundType"))
    {
        if (j["backgroundType"] == "COLOR")
        {
            integratorSetup->backgroundType = IntegratorSetup::COLOR;
            integratorSetup->backgroundColorTop = vec3(
                j["backgroundColorTop"][0].get<float>(),
                j["backgroundColorTop"][1].get<float>(),
                j["backgroundColorTop"][2].get<float>());

            integratorSetup->backgroundColorBottom = vec3(
                j["backgroundColorBottom"][0].get<float>(),
                j["backgroundColorBottom"][1].get<float>(),
                j["backgroundColorBottom"][2].get<float>());
        }
        else if (j["backgroundType"] == "TEXTURE")
        {
            integratorSetup->backgroundType = IntegratorSetup::TEXTURE;

            std::filesystem::path path(j["backgroundImage"].get<std::string>());
            // Only if the path is relative
            if (path.is_relative())
            {
                path = (std::filesystem::path(RESOURCES_DIR) / path).lexically_normal();
                // std::cout << "path background texture: " << path.string() << std::endl; // DEBUG
            }
            std::string utf8 = path.string();
            const char *filepath = utf8.c_str();
            integratorSetup->backgroundImage = make_shared<Image>(filepath);
        }
    }

    return integratorSetup;
}

const vector<shared_ptr<Object>> DataService::loadObjects(const nlohmann::json &jo, const nlohmann::json &jm)
{
    vector<shared_ptr<Object>> objects;
    std::unordered_map<std::string, shared_ptr<Material>> materials;

    // set to black by default, to indicate that the material does not have a valid shader.
    // The shader will be set to the correct one in the load function of the DataService.
    shared_ptr<Shader> base_shader = std::make_shared<ColorShader>(vec3(0.0f, 0.0f, 0.0f));

    shared_ptr<Material> defaultMaterial = MaterialFactory::getInstance().createMaterial(MaterialFactory::LAMBERTIAN);
    defaultMaterial->setShader(base_shader);

    for (auto &item : jm)
    {
        // Create material
        shared_ptr<Material> m = MaterialFactory::getInstance().createMaterial(
            item,
            MaterialFactory::getInstance().getIndexType(item["type"]));
        if (m.get() == nullptr)
        {
            std::cerr << "Warning: Material '" << item["name"] << "' has invalid type '" << item["type"] << "'. Using default material." << std::endl;
            materials[item["name"]] = defaultMaterial;
            continue;
        }

        materials[item["name"]] = m;

        //crea la nova shader amb la imatge del camp
        ShaderFactory::SHADER_TYPES shaderType = ShaderFactory::getInstance().getIndexType(item["shaderType"]);
        shared_ptr<Shader> s;
        if (shaderType == ShaderFactory::TEXTURE) {
            s = ShaderFactory::getInstance().createShader(item, shaderType);
        } else {
            s = ShaderFactory::getInstance().createShader(
                m->getAmbient(), m->getDiffuse(), m->getSpecular(), m->getShininess(), shaderType);
        }

        // In case the shader was not created successfully, we still want to load the material with its properties,
        // but using color shader with ks = black.
        if (s.get() == nullptr)
        {
            std::cerr << "Warning: Shader '" << item["shaderType"] << "' not found for material '" << item["name"] << "'. Using default shader." << std::endl;
            s = base_shader;
            continue;
        }

        m->setShader(s);
    }

    for (const auto &item : jo)
    {
        shared_ptr<Object> o = ObjectFactory::getInstance().createObject(
            item,
            ObjectFactory::getInstance().getIndexType(item["type"]));
        if (o.get() == nullptr)
        {
            std::cerr << "Warning: Object '" << item["name"] << "' has invalid type '" << item["type"] << "'. Skipping object." << std::endl;
            continue;
        }

        // if the related material was not found,
        // we still want to load the object with a default material,
        // but we log a warning message.
        if (materials.find(item["material"]) == materials.end())
        {
            std::cerr << "Warning: Material '" << item["material"] << "' not found for object '" << item["name"] << "'. Using default material." << std::endl;
            materials[item["material"]] = defaultMaterial;
        }

        o->setMaterial(materials[item["material"]]);

        objects.push_back(o);
    }

    return objects;
}

shared_ptr<Camera> DataService::loadCameraConfig(const nlohmann::json &j)
{
    std::vector<float> lookFrom = j["lookFrom"].get<std::vector<float>>();
    std::vector<float> lookAt = j["lookAt"].get<std::vector<float>>();
    std::vector<float> vup = j["vup"].get<std::vector<float>>();
    float vfov = j["vfov"].get<float>();
    float znear = j["znear"].get<float>();
    float zfar = j["zfar"].get<float>();

    // float aspectRatio = j["aspectRatio"];
    // unsigned int pixelsX = j["pixelsX"];

    return make_shared<Camera>(
        vec3(lookFrom[0], lookFrom[1], lookFrom[2]),
        vec3(lookAt[0], lookAt[1], lookAt[2]),
        vec3(vup[0], vup[1], vup[2]),
        vfov,
        znear,
        zfar);
}

const vec3 DataService::loadGlobalAmbientLight(const nlohmann::json &j)
{
    std::vector<float> globalAmbientLight = j["globalAmbientLight"].get<std::vector<float>>();
    return vec3(globalAmbientLight[0], globalAmbientLight[1], globalAmbientLight[2]);
}

const vector<shared_ptr<Light>> DataService::loadLights(const nlohmann::json &j)
{
    vector<shared_ptr<Light>> lights;

    for (const auto &item : j["lights"])
    {
        shared_ptr<Light> l = LightFactory::getInstance().createLight(
            item,
            LightFactory::getInstance().getIndexType(item["type"]));

        if (l.get() == nullptr)
        {
            std::cerr << "Warning: Light '" << item["name"] << "' has invalid type '" << item["type"] << "'. Skipping light." << std::endl;
            continue;
        }
        lights.push_back(l);
    }

    return lights;
}
