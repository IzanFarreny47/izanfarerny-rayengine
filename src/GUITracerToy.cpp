#include "GUITracerToy.hpp"

// : fileObj(false), fileTexture(false), setup(nullptr), selectedShading("Color") {
GUITracerToy::GUITracerToy()
{
}

GUITracerToy::~GUITracerToy()
{
}

// Funció per renderitzar la interfície de configuració
bool GUITracerToy::renderSetupGUI()
{
    // Estil de la GUI
    // Setup Dear ImGui style
    ImGui::StyleColorsDark();
    ImGuiStyle& style = ImGui::GetStyle();
    style.Colors[ImGuiCol_Text] = ImVec4(1, 1, 1, 1);

    bool updated = renderMenus();
    updated |= renderControls();
    return updated;
}

bool GUITracerToy::renderControls()
{
    // Configuració de la finestra
    ImGuiViewport* viewport = ImGui::GetMainViewport();
    ImVec2 pos = viewport->Pos;
    pos.y += ImGui::GetFrameHeight(); // alçada del menu bar

    ImGui::SetNextWindowPos(
        ImVec2(viewport->Pos.x,
            viewport->Pos.y + ImGui::GetFrameHeight()),
        ImGuiCond_FirstUseEver);

    ImGui::SetNextWindowSizeConstraints(ImVec2(700, 700), ImVec2(1200, 2000));
    ImGui::Begin("Configuració de la visualització", nullptr, ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_AlwaysVerticalScrollbar | ImGuiWindowFlags_NoMove);
    float msegons = Controller::getInstance()->getRenderTime();

    ImGui::Text("Temps de visualització %.3f ms/frame (%.1f FPS)", msegons, 1000.0f / msegons);

    bool updated = false;

    ImGui::Separator();
    if (ImGui::CollapsingHeader("Configuració d'escena aleatòria", ImGuiTreeNodeFlags_DefaultOpen)) {

        if (ImGui::SliderInt("Nombre d'esferes", &setup->numSpheres, 1, 20))
        {
            Controller::getInstance()->generateRandomSpheres(setup->numSpheres);
            updated = true;
        }
    }

    // SECCIÓ CÀMERA
    ImGui::Separator();
    if (ImGui::CollapsingHeader("Càmera", ImGuiTreeNodeFlags_DefaultOpen)) {

        float camPos[3] = { setup->camera->position.x, setup->camera->position.y, setup->camera->position.z };
        float vrpPos[3] = { setup->camera->vrp.x, setup->camera->vrp.y, setup->camera->vrp.z };

        bool updatedCamera = false;
        updatedCamera |= (ImGui::SliderFloat("Angle de camp", &setup->camera->fov, 0.0f, 150.0f));
        updatedCamera |= ImGui::SliderFloat3("Observador", camPos, -50.0f, 50.0f);
        updatedCamera |= ImGui::SliderFloat3("VRP", vrpPos, -20.0f, 20.0f);
        updatedCamera |= ImGui::SliderFloat("Pla més proper", &setup->camera->znear, 0.01f, 10.0f);
        updatedCamera |= ImGui::SliderFloat("Pla més llunyà", &setup->camera->zfar, 10.0f, 1000.0f);

        if (updatedCamera)
        {
            setup->camera->position = vec3(camPos[0], camPos[1], camPos[2]);
            setup->camera->vrp = vec3(vrpPos[0], vrpPos[1], vrpPos[2]);
            // Actualitzem la càmera al controller. TO DO: tenir en compte la resta de paràmetres de la càmera (znear, zfar)
            Controller::getInstance()->updateCamera();
        }
        updated |= updatedCamera;
    }

    // Lighting Section
    ImGui::Separator();
    if (ImGui::CollapsingHeader("Il·luminació", ImGuiTreeNodeFlags_DefaultOpen)) {
        bool updatedLighting = false;
        // Global ambient settings
        ImGui::Text("Llum Ambient Global");
        if (renderColorPicker("Llum Ambient Global", &setup->globalAmbientLight))
        {
            updatedLighting = true;
            Controller::getInstance()->updateGlobalAmbientLight();
        }

        // Light management buttons
        if (ImGui::Button("Afegeix una llum") && setup->lights.size() < static_cast<size_t>(setup->maxLights))
        {
            updatedLighting = true;
            setup->addLight();
            // glWidget.updateSingleLight(setup.lights.size()-1);
            Controller::getInstance()->updateAllLights();
        }

        ImGui::SameLine();

        if (ImGui::Button("Esborra la darrera llum") && setup->lights.size() > 1)
        {
            updatedLighting = true;
            setup->removeLight(setup->lights.size() - 1);
            Controller::getInstance()->updateAllLights();
        }

        // Display number of lights
        ImGui::TextColored(ImVec4(0.0f, 1.0f, 1.0f, 1.0f), "Llums: %zu/%d", setup->lights.size(), setup->maxLights);

        // Individual light controls
        for (size_t i = 0; i < setup->lights.size(); i++)
        {
            // Create a collapsible section for each light
            std::string lightLabel = "Llum " + std::to_string(i + 1);
            if (ImGui::CollapsingHeader(lightLabel.c_str()))
            {
                // Add a unique ID for each control to avoid conflicts
                ImGui::PushID(i);

                // Enable/disable light
                bool enabled = setup->lights[i].isEnabled();
                if (ImGui::Checkbox("Activada", &enabled))
                {
                    setup->lights[i].setEnabled(enabled);
                    updatedLighting = true;
                    Controller::getInstance()->updateAllLights();
                }

                if (!enabled)
                {
                    ImGui::PopID();
                    continue;
                }
                // Light position - keep as sliders
                float position[3] = {
                    setup->lights[i].getPos().x,
                    setup->lights[i].getPos().y,
                    setup->lights[i].getPos().z };

                if (ImGui::SliderFloat3("Posició", position, -25.0f, 25.0f))
                {
                    setup->lights[i].setPos(vec3(position[0], position[1], position[2]));
                    updatedLighting = true;
                    Controller::getInstance()->updateAllLights();
                    //                glWidget.updateSingleLight(i);
                }

                // Light colors - use color pickers
                ImGui::TextColored(ImVec4(0.0f, 1.0f, 1.0f, 1.0f), "Colors de la llum:");

                // Create unique labels for each light's color pickers
                std::string ambientLabel = "Ambient " + std::to_string(i+1);
                std::string diffuseLabel = "Difusa " + std::to_string(i+1);
                std::string specularLabel = "Especular " + std::to_string(i+1);

                // Ambient color picker
                vec3 Ia = setup->lights[i].getIa();
                if (renderColorPicker(ambientLabel.c_str(), &Ia))
                {
                    setup->lights[i].setIa(Ia);
                    updatedLighting = true;
                    Controller::getInstance()->updateAllLights();
                }

                // Diffuse color picker
                vec3 Id = setup->lights[i].getId();
                if (renderColorPicker(diffuseLabel.c_str(), &Id))
                {
                    setup->lights[i].setId(Id);
                    updatedLighting = true;
                    Controller::getInstance()->updateAllLights();
                }

                // Specular color picker
                vec3 Is = setup->lights[i].getIs();
                if (renderColorPicker(specularLabel.c_str(), &Is))
                {
                    setup->lights[i].setIs(Is);
                    updatedLighting = true;
                    Controller::getInstance()->updateAllLights();
                }

                // Remove this specific light button
                if (setup->lights.size() > 1 && ImGui::Button("Esborra aquesta llum"))
                {
                    setup->removeLight(i);
                    updatedLighting = true;
                    Controller::getInstance()->updateAllLights();
                    ImGui::PopID();
                    break; // Break to avoid issues with the removed element
                }

                ImGui::PopID();
            }
        }
        updated |= updatedLighting;
    }

    // Integrator settings
     bool updatedIntegrator = false;
    ImGui::Separator();
    if (ImGui::CollapsingHeader("Configuració dels integradors", ImGuiTreeNodeFlags_DefaultOpen)) {
        updatedIntegrator |=  (ImGui::Checkbox("Ombres", &setup->integratorSetup->shadowEnabled));
        ImGui::SameLine();
        updatedIntegrator |= ImGui::SliderInt("Màxima Profunditat", &setup->integratorSetup->maxDepth, 0, 10);
        if (ImGui::Checkbox("Acceleració BB", &setup->integratorSetup->boundingBoxActivated)) {
            Controller::getInstance()->updateBoundingBox();
            updatedIntegrator = true;
        }
        updatedIntegrator |= ImGui::SliderInt("Nombre de Rajos per Pixel", &setup->integratorSetup->raysPerPixel, 1, 100); 
        updated |= updatedIntegrator;
    }

    // Background settings
    bool updatedBackground = false;
    int selectedBackgroundType= (setup->integratorSetup->backgroundType == IntegratorSetup::COLOR) ? 0 : 1;
    // SECCIÓ FONS
      ImGui::Separator();
    if (ImGui::CollapsingHeader("Selecció del Fons", ImGuiTreeNodeFlags_DefaultOpen))
    {

        ImGui::RadioButton("Color", &selectedBackgroundType, 0);
        ImGui::SameLine();
        ImGui::RadioButton("Textura", &selectedBackgroundType, 1);

        if (selectedBackgroundType == 0)
        {   
            setup->integratorSetup->backgroundType = IntegratorSetup::COLOR;
            updatedBackground |= renderColorPicker("Color de Fons", &setup->integratorSetup->backgroundColorTop);
            updatedBackground |= renderColorPicker("Color de Fons Inferior", &setup->integratorSetup->backgroundColorBottom);
        }
        else
        {
            setup->integratorSetup->backgroundType = IntegratorSetup::TEXTURE;
            updatedBackground |= backgroundDialog();
        }
    }
    updated |= updatedBackground;

    // TODO: afegir més paràmetres si et calen
    ImGui::End();
    return updated;
}

bool GUITracerToy::renderMenus()
{
    // dialogs keys
    std::string loadSceneDialogKey = "LoadSceneDialog";
    std::string saveRenderingDialogKey = "SaveRenderingDialog";
    std::string saveAnimationDialogKey = "SaveAnimationDialog";
    bool updated = false;

    // Menú superior
        // Determinarem quin integrador és seleccionat actualment a partir del setup
        std::string selectedIntegrator = (setup->selectedIntegrator == "RAYTRACING") ? "RayTracing" : "RayCasting";

    if (ImGui::BeginMainMenuBar())
    {
        if (ImGui::BeginMenu("Fitxers"))
        {
            if (ImGui::MenuItem("Obrir Escena..."))
            {
                std::cout << "Obrir una escena des del disc ..." << std::endl;
                fileDialog(loadSceneDialogKey, "Selecciona un fitxer", ".json,.txt");
            }

            if (ImGui::MenuItem("Guardar la visualització actual..."))
            {
                std::cout << "Guardant la visualització actual..." << std::endl;
                fileDialog(saveRenderingDialogKey, "Selecciona un fitxer per guardar la imatge", ".png,.jpg,.bmp,.tga");
            }

            if (ImGui::MenuItem("Guardar Animació...."))
            {
                std::cout << "Guardant l'animació..." << std::endl;
                fileDialog(saveAnimationDialogKey, "Selecciona un prefix per als frames de l'animació", ".png,.jpg,.bmp");
            }

            ImGui::EndMenu();
        }

        if (ImGui::BeginMenu("Integradors"))
        {
            if (ImGui::MenuItem("RayCasting", NULL, selectedIntegrator == "RayCasting"))
            {
                setup->selectedIntegrator = "RAYCASTING";
                Controller::getInstance()->updateIntegrator();
                updated = true;
            }

            if (ImGui::MenuItem("RayTracing", NULL, selectedIntegrator == "RayTracing"))
            {
                setup->selectedIntegrator = "RAYTRACING";
                Controller::getInstance()->updateIntegrator();
                updated = true;
            }

            ImGui::EndMenu();
        }

        ImGui::EndMainMenuBar();
    }

    // Mostrar les opcions seleccionades a la interfície

    updated |= handleFileDialog(saveRenderingDialogKey, std::bind(&Controller::saveImage, Controller::getInstance(), std::placeholders::_1));
    updated |= handleFileDialog(saveAnimationDialogKey, std::bind(&Controller::saveAnimation, Controller::getInstance(), std::placeholders::_1));
    updated |= handleFileDialog(loadSceneDialogKey, std::bind(&Controller::loadScene, Controller::getInstance(), std::placeholders::_1));
    return updated;
}

// Definim un widget que obre un diàleg de selecció de fitxers
bool GUITracerToy::backgroundDialog()
{
    ImGui::Text("Nom del fitxer de textura:");

    // Botó per obrir el diàleg
    if (ImGui::Button("Obrir fitxer"))
    {
        fileDialog("ChooseBackgroundImage", "Escull un fitxer", ".jpg,.ppm,.png,.jpeg");
    }

    return handleFileDialog("ChooseBackgroundImage",
        [this](const char* filePath)
        {
            if (setup->integratorSetup->backgroundImage != nullptr)
            {
                setup->integratorSetup->backgroundImage->freeImage();
            }
            setup->integratorSetup->backgroundImage = make_shared<Image>(filePath);
            // cout << "Fons actualitzat amb la imatge: " << filePath << endl;   DEBUG

            return true;
        });
}

bool GUITracerToy::renderColorPicker(const char* label, glm::vec3* color)
{
    static std::unordered_map<std::string, bool> showColorPicker;
    bool changed = false;

    if (ImGui::ColorEdit3(label, &color->x))
    {
        changed = true; // Notifica un canvi de color
    }

    // Si es fa clic, alterna l'estat d'aquest color picker (obert/tancat)
    if (ImGui::IsItemClicked())
    {
        showColorPicker[label] = !showColorPicker[label];
    }

    // Si el ColorPicker està obert, mostra'l
    if (showColorPicker[label])
    {
        ImGui::SetNextWindowPos(ImGui::GetMousePos(), ImGuiCond_Appearing);
        ImGui::Begin(label, &showColorPicker[label], ImGuiWindowFlags_NoCollapse);
        if (ImGui::ColorPicker3("Escull un color", &color->x))
        {
            changed = true; // Notifica el canvi de color
        }
        ImGui::End();
    }

    // Quan un color picker es tanca, força un refresc manualment
    if (!showColorPicker[label])
    {
        glfwPostEmptyEvent(); // Notifica GLFW per evitar bloquejos
    }
    // ImGui::PopStyleColor(6);
    return changed;
}

// Initialitza el diàleg de fitxers per a carregar i guardar fitxers
void GUITracerToy::fileDialog(const std::string& vKey, const std::string& vTitle, const char* vFilters)
{
    IGFD::FileDialogConfig setupFile;
    setupFile.path = std::string(RESOURCES_DIR);   // Ruta inicial
    setupFile.flags = ImGuiFileDialogFlags_Modal; // Opcional: obrir com a modal
    setupFile.sidePaneWidth = 800;                // Mida del diàleg
    
    if (firstOpen)
    {
        ImGui::SetNextWindowSize(ImVec2(600, 400), ImGuiCond_Always);
        firstOpen = false;
    }

    // Obrir el diàleg
    ImGuiFileDialog::Instance()->OpenDialog(vKey, vTitle, vFilters, setupFile);
}

// Mostra el diàleg de fitxers i gestiona la selecció amb una funcio callback
bool GUITracerToy::handleFileDialog(const std::string& vKey, std::function<bool(const char*)> callback)
{
    bool updated = false;
    // Mostrar el diàleg quan estigui obert
    if (ImGuiFileDialog::Instance()->Display(vKey, 32, ImVec2(600, 400)))
    {
        // ✅ Si l'usuari ha seleccionat un fitxer, el retornem
        if (ImGuiFileDialog::Instance()->IsOk())
        {
            std::string selectedFile = ImGuiFileDialog::Instance()->GetFilePathName();
            ImGui::Text("Fitxer seleccionat: %s", ImGuiFileDialog::Instance()->GetCurrentFileName().c_str());

            const char* filepath = selectedFile.c_str();
            updated = callback(filepath);
        }
        ImGuiFileDialog::Instance()->Close();
    }
    return updated;
}
