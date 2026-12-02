#pragma once

#include "smmg/core/Input.h"

#include <glm/vec3.hpp>
#include <string>

struct GLFWwindow;

namespace smmg {

struct AppConfig {
    std::string title = "SMMG3D";
    int width = 1280;
    int height = 720;
    int glMajor = 4;
    int glMinor = 6;
    bool vsync = true;
    int msaaSamples = 4;
    glm::vec3 clearColor{0.1f, 0.1f, 0.12f};
};

// Clasa de baza pentru orice aplicatie (laborator).
//
// Mostenim din Application si suprascriem doar metodele de care avem nevoie:
//
//   class Lab01 : public smmg::Application {
//       void OnInit() override;            // o singura data, dupa crearea contextului OpenGL
//       void OnUpdate(float dt) override;  // la fiecare cadru: logica, input
//       void OnRender() override;          // la fiecare cadru: desenare
//       void OnGui() override;             // la fiecare cadru: ferestre ImGui
//   };
//
//   int main() { Lab01 app; return app.Run(); }
//
// Taste predefinite: Esc inchide aplicatia, F5 reincarca toate shaderele.
class Application {
public:
    explicit Application(AppConfig config = {});
    virtual ~Application();

    Application(const Application&) = delete;
    Application& operator=(const Application&) = delete;

    // Porneste bucla principala. Intoarce 0 la iesire normala.
    int Run();
    // Cere inchiderea aplicatiei la sfarsitul cadrului curent.
    void Quit();

    Input& GetInput() { return input; }
    const Input& GetInput() const { return input; }
    GLFWwindow* GetWindow() const { return window; }

    int Width() const { return framebufferWidth; }
    int Height() const { return framebufferHeight; }
    float AspectRatio() const;
    // Timpul (secunde) de la pornirea aplicatiei.
    double Time() const;
    const AppConfig& Config() const { return config; }

protected:
    virtual void OnInit() {}
    virtual void OnUpdate(float /*deltaTime*/) {}
    virtual void OnRender() {}
    virtual void OnGui() {}
    virtual void OnResize(int /*width*/, int /*height*/) {}
    virtual void OnShutdown() {}

    // Culoarea de fundal folosita la inceputul fiecarui cadru.
    glm::vec3 clearColor;

private:
    bool CreateWindowAndContext();
    void InitGui();
    void ShutdownGui();
    void BeginGuiFrame();
    void EndGuiFrame();
    void SaveScreenshot(const std::string& path) const;

    static void FramebufferSizeCallback(GLFWwindow* window, int width, int height);

    AppConfig config;
    GLFWwindow* window = nullptr;
    Input input;
    int framebufferWidth = 0;
    int framebufferHeight = 0;
    bool guiEnabled = false;
};

} // namespace smmg
