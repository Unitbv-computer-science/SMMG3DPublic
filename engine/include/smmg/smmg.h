#pragma once

// Include tot engine-ul dintr-o data. In laboratoare: #include <smmg/smmg.h>

#include <glad/gl.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "smmg/core/Application.h"
#include "smmg/core/Input.h"
#include "smmg/core/Log.h"
#include "smmg/core/Paths.h"
#include "smmg/gl/Buffer.h"
#include "smmg/gl/Framebuffer.h"
#include "smmg/gl/Shader.h"
#include "smmg/gl/Texture.h"
#include "smmg/procedural/PerlinNoise.h"
#include "smmg/renderer/GeometryGenerator.h"
#include "smmg/renderer/Mesh.h"
#include "smmg/scene/Camera.h"
#include "smmg/scene/Transform.h"

#if SMMG_WITH_ASSIMP
#include "smmg/renderer/Model.h"
#endif

#if SMMG_WITH_IMGUI
#include <imgui.h>
#endif
