# CMakeList.txt : Top-level CMake project file, do global configuration
# and include sub-projects here.
#
cmake_minimum_required(VERSION 3.25)

# Enable Hot Reload for MSVC compilers if supported.
if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

project("Boids3D")

# Include sub-projects.
# add_subdirectory ("Boids3D")


# Use C++20
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Locate external libraries
find_package(OpenGL REQUIRED)
find_package(glfw3 CONFIG REQUIRED)
find_package(glm CONFIG REQUIRED)
find_package(glad CONFIG REQUIRED)

# Create executable from source files
# add_executable(GraphicsEngine
#     src/main.cpp
#     src/Renderer.cpp
#     include/Renderer.h
# )
add_executable(Boids3D
    Boids3D/main.cpp
    Boids3D/main.h
    Boids3D/Shader.cpp
    Boids3D/Shader.h
    Boids3D/Boid.h
    Boids3D/Boid.cpp
)

target_compile_definitions(Boids3D PRIVATE BOIDS_SHADER_DIR="${CMAKE_SOURCE_DIR}/shaders")
set_target_properties(Boids3D PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")

# Tell compiler where project headers live
# target_include_directories(GraphicsEngine PRIVATE
#     ${CMAKE_CURRENT_SOURCE_DIR}/include
# )

# Link libraries to our application
target_link_libraries(Boids3D PRIVATE
    OpenGL::GL
    glfw
    glm::glm
    glad::glad
)

# Enable warnings
if(MSVC)
    target_compile_options(Boids3D PRIVATE /W4)
else()
    target_compile_options(Boids3D PRIVATE
        -Wall -Wextra -Wpedantic
    )
endif()
