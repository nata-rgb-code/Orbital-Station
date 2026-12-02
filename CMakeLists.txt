cmake_minimum_required(VERSION 3.21)
project(OrbitalStation VERSION 1.0 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
find_package(Qt6 6.2 REQUIRED COMPONENTS Widgets OpenGL OpenGLWidgets Gui)
qt_add_executable(OrbitalStation
 main.cpp
 src/app/MainWindow.cpp src/app/MainWindow.h
 src/app/OpenGLWidget.cpp src/app/OpenGLWidget.h
 src/core/Scene.cpp src/core/Scene.h
 src/core/SceneNode.cpp src/core/SceneNode.h
 src/core/Transform.cpp src/core/Transform.h
 src/objects/SpaceStation.cpp src/objects/SpaceStation.h
 src/objects/Spacecraft.cpp src/objects/Spacecraft.h
 src/objects/Satellite.cpp src/objects/Satellite.h
 src/objects/Earth.cpp src/objects/Earth.h
 src/graphics/Renderer.cpp src/graphics/Renderer.h
 src/graphics/Camera.cpp src/graphics/Camera.h
 src/graphics/Mesh.cpp src/graphics/Mesh.h
 src/graphics/Material.cpp src/graphics/Material.h
 src/graphics/TextureManager.cpp src/graphics/TextureManager.h
 src/simulation/FlightController.cpp src/simulation/FlightController.h
 src/simulation/OrbitAnimator.cpp src/simulation/OrbitAnimator.h
 src/simulation/DockingSystem.cpp src/simulation/DockingSystem.h
)
qt_add_resources(OrbitalStation resources PREFIX "/" FILES
 shaders/object.vert shaders/object.frag
 shaders/planet.vert shaders/planet.frag
 shaders/skybox.vert shaders/skybox.frag shaders/postprocess.frag
)
target_link_libraries(OrbitalStation PRIVATE Qt6::Widgets Qt6::Gui Qt6::OpenGL Qt6::OpenGLWidgets)
set_target_properties(OrbitalStation PROPERTIES WIN32_EXECUTABLE TRUE MACOSX_BUNDLE TRUE)
