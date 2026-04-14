#pragma once

#include <memory>
#include <glm/glm.hpp>
#include <unordered_map>
#include "imgui.h"

#include "ImGuiFileDialog/ImGuiFileDialog.h"

#include "Controller.hpp"

using namespace glm;
using namespace std;

class GUITracerToy
{
private:
    std::shared_ptr<Setup> setup;
    bool firstOpen = true;

public:
    GUITracerToy();
    GUITracerToy(int ww, int wh)
    {
        setup = std::make_shared<Setup>(ww, wh);
    };

    ~GUITracerToy();

    void initStyle(ImGuiStyle &style);

    bool renderSetupGUI();
    bool renderControls();
    bool renderMenus();

    std::shared_ptr<Setup> getSetup() { return setup; }

    bool renderColorPicker(const char *label, glm::vec3 *color);
    bool backgroundDialog();

    void fileDialog(const std::string &vKey, const std::string &vTitle, const char *vFilters);
    bool handleFileDialog(const std::string& vKey, std::function<bool(const char*)> callback);
};
