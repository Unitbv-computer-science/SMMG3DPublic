#pragma once

// Include tot engine-ul dintr-o data. In laboratoare: #include <smmg/smmg.h>

#include <glad/gl.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "smmg/audio/Audio.h"
#include "smmg/core/Application.h"
#include "smmg/core/Input.h"
#include "smmg/core/Log.h"
#include "smmg/core/Paths.h"
#include "smmg/fx/Billboards.h"
#include "smmg/fx/Clouds.h"
#include "smmg/fx/Particles.h"
#include "smmg/fx/SceneShader.h"
#include "smmg/fx/Sky.h"
#include "smmg/geo/GeoJson.h"
#include "smmg/geo/HeightField.h"
#include "smmg/geo/Srtm.h"
#include "smmg/gl/Buffer.h"
#include "smmg/gl/Framebuffer.h"
#include "smmg/gl/Shader.h"
#include "smmg/gl/Texture.h"
#include "smmg/procedural/PerlinNoise.h"
#include "smmg/renderer/GeometryGenerator.h"
#include "smmg/renderer/Mesh.h"
#include "smmg/scene/Camera.h"
#include "smmg/scene/Collision.h"
#include "smmg/scene/Spline.h"
#include "smmg/scene/Transform.h"

#if SMMG_WITH_ASSIMP
#include "smmg/renderer/Model.h"
#endif

#if SMMG_WITH_IMGUI
#include <imgui.h>
#include "smmg/ui/Hud.h"
#include "smmg/ui/SimulationPanel.h"
#endif
