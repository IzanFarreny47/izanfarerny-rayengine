#include <iostream>
#include <vector>

#define GL_SILENCE_DEPRECATION

#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "imgui.h"
#include "backends/imgui_impl_glfw.h"
#include "backends/imgui_impl_opengl3.h"

#include "GUITracerToy.hpp"
#include "Controller.hpp"

using namespace glm;
using namespace std;

// Configuració inicial
const int WINDOW_WIDTH = 800;
const int WINDOW_HEIGHT = 600;
int fbWidth, fbHeight;

// Inicialitzacions de GL
bool initializeGLFW();

GLFWwindow *createWindow(int width, int height, const char *title);

// Callbacks d'events
void glfw_error_callback(int error, const char *description);

int main()
{
    // 1. Inicialització de GLFW
    if (!initializeGLFW())
        return -1;

    std::cout << "RAY Tracing inicialitzat" << std::endl;

    // 2. Configuració d'OpenGL per Legacy (GLFW 2.1)
    // Create window with graphics context
    GLFWwindow *window = createWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "TracerToy 2025-26");
    if (window == NULL)
    {
        std::cerr << "Error al crear la finestra main" << std::endl;
        return -1;
    }

    // 3. Creació de la finestra de la GUI
    glfwWindowHint(GLFW_VISIBLE, GLFW_FALSE);

    GLFWwindow *guiWindow = glfwCreateWindow(700, 700, "Configuració - TracerToy", nullptr, window);
    if (!guiWindow)
    {
        std::cerr << "Error al crear la finestra de la GUI\n";
        glfwTerminate();
        return -1;
    }

    glfwShowWindow(guiWindow);

    // 4. Inicialització de ImGui per a la finestra de la GUI
    glfwMakeContextCurrent(guiWindow);
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui_ImplGlfw_InitForOpenGL(guiWindow, true);
    ImGui_ImplOpenGL3_Init("#version 120"); // Compatible amb OpenGL 2.1

    // 5. Creació de la GUI i inicialització de la configuració
    glViewport(0, 0, fbWidth, fbHeight);
    GUITracerToy *gui = new GUITracerToy(fbWidth, fbHeight);

    // 6. Inicialitzacio del món virtual per defecte dins del contructor del controller
    if (Controller::getInstance())
    {
        // Posem la configuració de la GUI al controlador
        Controller::getInstance()->setSetup(gui->getSetup());
    }
    else
    {
        std::cerr << "Error al crear el controlador" << std::endl;
        return -1;
    }

    bool needsToRender = true;
    // 7. Bucle principal d'events d'ambdues finestres
    while (!glfwWindowShouldClose(window) && !glfwWindowShouldClose(guiWindow))
    {
        // Processament d'events
        glfwPollEvents();

        // Renderitza el món (OpenGL) a la finestra de rendering
        glfwMakeContextCurrent(window);

        if (needsToRender)
        {
            Controller::getInstance()->renderScene();
            glfwSwapBuffers(window);
        }

        // Renderitza la GUI a la segona finestra
        glfwMakeContextCurrent(guiWindow);
        ImGui_ImplOpenGL3_NewFrame();
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        needsToRender = gui->renderSetupGUI();

        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
        glfwSwapBuffers(guiWindow);
    }

    // Alliberar recursos
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();

    glfwDestroyWindow(window);
    glfwDestroyWindow(guiWindow);
    glfwTerminate();

    return 0;
}

// Initialize GLFW with error callback
bool initializeGLFW()
{
    glfwSetErrorCallback(glfw_error_callback);
    if (!glfwInit())
    {
        std::cerr << "Failed to initialize GLFW" << std::endl;
        return false;
    }
    return true;
}

// Create and configure window
GLFWwindow *createWindow(int width, int height, const char *title)
{
    // Configure OpenGL 3.3 Core Profile
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 2);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);

    // Create window
    GLFWwindow *window = glfwCreateWindow(width, height, title, NULL, NULL);
    if (window == NULL)
    {
        std::cerr << "Failed to create GLFW window\n";
        glfwTerminate();
        return NULL;
    }

    glfwSetWindowAttrib(window, GLFW_RESIZABLE, GLFW_FALSE);
    glfwMakeContextCurrent(window);
    glfwSwapInterval(1); // Enable vsync

    glfwGetFramebufferSize(window, &fbWidth, &fbHeight);
    glViewport(0, 0, fbWidth, fbHeight);
    glfwSetCursorPosCallback(window, nullptr); // Això fa que GLFW ignori els moviments del ratolí

    return window;
}

// Callbacks

void glfw_error_callback(int error, const char *description)
{
    std::cerr << "Glfw Error " << error << ": " << description << std::endl;
}
