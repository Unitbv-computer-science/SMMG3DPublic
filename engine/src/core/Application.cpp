#include "smmg/core/Application.h"

#include "smmg/core/Log.h"
#include "smmg/gl/Debug.h"
#include "smmg/gl/Shader.h"

#include <glad/gl.h>
#include <GLFW/glfw3.h>

#if SMMG_WITH_IMGUI
#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>
#endif

#include <algorithm>
#include <cstdlib>
#include <stdexcept>
#include <vector>

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include <stb_image_write.h>

namespace smmg {

namespace {

void GlfwErrorCallback(int code, const char* description)
{
    log::Error("GLFW ({}): {}", code, description);
}

// Variabile de mediu folosite la testarea automata (CI):
//   SMMG_MAX_FRAMES=N      inchide aplicatia dupa N cadre
//   SMMG_SCREENSHOT=a.png  salveaza ultimul cadru inainte de inchidere
int EnvInt(const char* name, int fallback)
{
    const char* value = std::getenv(name);
    return value ? std::atoi(value) : fallback;
}

} // namespace

Application::Application(AppConfig cfg)
    : clearColor(cfg.clearColor), config(std::move(cfg))
{
    glfwSetErrorCallback(GlfwErrorCallback);
    if (!glfwInit()) {
        throw std::runtime_error("glfwInit a esuat");
    }
    if (!CreateWindowAndContext()) {
        glfwTerminate();
        throw std::runtime_error("Nu am putut crea fereastra OpenGL");
    }
    InitGui();
}

Application::~Application()
{
    ShutdownGui();
    if (window) {
        glfwDestroyWindow(window);
    }
    glfwTerminate();
}

bool Application::CreateWindowAndContext()
{
    auto tryCreate = [this](int major, int minor) {
        glfwDefaultWindowHints();
        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, major);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, minor);
        glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
        glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE);
        glfwWindowHint(GLFW_SAMPLES, config.msaaSamples);
#ifndef NDEBUG
        glfwWindowHint(GLFW_OPENGL_DEBUG_CONTEXT, GLFW_TRUE);
#endif
        return glfwCreateWindow(config.width, config.height, config.title.c_str(), nullptr, nullptr);
    };

    window = tryCreate(config.glMajor, config.glMinor);
    if (!window) {
        log::Error("Placa video nu suporta OpenGL {}.{} core.", config.glMajor, config.glMinor);
        return false;
    }

    glfwMakeContextCurrent(window);
    glfwSwapInterval(config.vsync ? 1 : 0);
    glfwSetWindowUserPointer(window, this);
    glfwSetFramebufferSizeCallback(window, FramebufferSizeCallback);

    if (!gladLoadGL(glfwGetProcAddress)) {
        log::Error("gladLoadGL a esuat");
        return false;
    }

    log::Info("OpenGL {} | {} | {}",
              reinterpret_cast<const char*>(glGetString(GL_VERSION)),
              reinterpret_cast<const char*>(glGetString(GL_RENDERER)),
              reinterpret_cast<const char*>(glGetString(GL_VENDOR)));

    gl::EnableDebugOutput();

    glfwGetFramebufferSize(window, &framebufferWidth, &framebufferHeight);
    glViewport(0, 0, framebufferWidth, framebufferHeight);

    input.Attach(window);
    return true;
}

void Application::InitGui()
{
#if SMMG_WITH_IMGUI
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui::GetIO().IniFilename = nullptr;
    ImGui::StyleColorsDark();
    // install_callbacks = true: ImGui inlantuie callback-urile noastre de input.
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 460 core");
    guiEnabled = true;
#endif
}

void Application::ShutdownGui()
{
#if SMMG_WITH_IMGUI
    if (guiEnabled) {
        ImGui_ImplOpenGL3_Shutdown();
        ImGui_ImplGlfw_Shutdown();
        ImGui::DestroyContext();
        guiEnabled = false;
    }
#endif
}

void Application::BeginGuiFrame()
{
#if SMMG_WITH_IMGUI
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();
    input.guiWantsMouse = ImGui::GetIO().WantCaptureMouse;
    input.guiWantsKeyboard = ImGui::GetIO().WantCaptureKeyboard;
#endif
}

void Application::EndGuiFrame()
{
#if SMMG_WITH_IMGUI
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
#endif
}

int Application::Run()
{
    const int maxFrames = EnvInt("SMMG_MAX_FRAMES", -1);
    const char* screenshot = std::getenv("SMMG_SCREENSHOT");

    try {
        OnInit();
    } catch (const std::exception& e) {
        log::Error("OnInit: {}", e.what());
        return 1;
    }

    double lastTime = glfwGetTime();
    int frame = 0;

    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();
        input.AfterPollEvents();

        const double now = glfwGetTime();
        const float deltaTime = static_cast<float>(std::min(now - lastTime, 0.1));
        lastTime = now;

        BeginGuiFrame();

        if (input.WasKeyPressed(GLFW_KEY_ESCAPE)) {
            Quit();
        }
        if (input.WasKeyPressed(GLFW_KEY_F5)) {
            gl::Shader::ReloadAll();
        }

        OnUpdate(deltaTime);

        glViewport(0, 0, framebufferWidth, framebufferHeight);
        glClearColor(clearColor.r, clearColor.g, clearColor.b, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);

        OnRender();
        OnGui();
        EndGuiFrame();

        ++frame;
        const bool lastFrame = (maxFrames > 0 && frame >= maxFrames);
        if (lastFrame && screenshot) {
            SaveScreenshot(screenshot);
        }

        glfwSwapBuffers(window);
        input.EndFrame();

        if (lastFrame) {
            Quit();
        }
    }

    OnShutdown();
    return 0;
}

void Application::Quit()
{
    glfwSetWindowShouldClose(window, GLFW_TRUE);
}

float Application::AspectRatio() const
{
    return framebufferHeight > 0 ? static_cast<float>(framebufferWidth) / static_cast<float>(framebufferHeight)
                                 : 1.0f;
}

double Application::Time() const
{
    return glfwGetTime();
}

void Application::SaveScreenshot(const std::string& path) const
{
    const int w = framebufferWidth;
    const int h = framebufferHeight;
    std::vector<unsigned char> pixels(static_cast<size_t>(w) * h * 3);
    glPixelStorei(GL_PACK_ALIGNMENT, 1);
    glReadBuffer(GL_BACK);
    glReadPixels(0, 0, w, h, GL_RGB, GL_UNSIGNED_BYTE, pixels.data());
    stbi_flip_vertically_on_write(1);
    if (stbi_write_png(path.c_str(), w, h, 3, pixels.data(), w * 3)) {
        log::Info("Captura salvata in {}", path);
    } else {
        log::Error("Nu am putut salva captura in {}", path);
    }
}

void Application::FramebufferSizeCallback(GLFWwindow* window, int width, int height)
{
    auto* app = static_cast<Application*>(glfwGetWindowUserPointer(window));
    if (!app || width == 0 || height == 0) {
        return; // fereastra minimizata
    }
    app->framebufferWidth = width;
    app->framebufferHeight = height;
    app->OnResize(width, height);
}

} // namespace smmg
