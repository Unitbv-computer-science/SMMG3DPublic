#pragma once

namespace smmg::gl {

// Activeaza mesajele de eroare ale driverului OpenGL (glDebugMessageCallback).
// Erorile apar in consola cu sursa si tipul lor; nu mai e nevoie de glGetError peste tot.
void EnableDebugOutput();

} // namespace smmg::gl
