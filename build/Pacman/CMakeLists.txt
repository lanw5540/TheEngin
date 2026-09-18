cmake_minimum_required(VERSION 3.10)
project(Pacman)
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_C_STANDARD 99)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -pthread -static-libgcc -static-libstdc++")
set(CMAKE_C_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} -DKINC_STATIC_COMPILE -DUSE_SDL")
set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} -DKINC_STATIC_COMPILE -DUSE_SDL")
set(CMAKE_C_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} -DKINC_STATIC_COMPILE -DUSE_SDL -DNDEBUG")
set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} -DKINC_STATIC_COMPILE -DUSE_SDL -DNDEBUG")
include_directories(
  "D:/WilliamL/EnginDeJeu/Homer/Pacman/includes/**"
  "D:/WilliamL/EnginDeJeu/Homer/TheEngine/includes"
  "D:/WilliamL/EnginDeJeu/Homer/sdl/include"
  "C:/Program Files (x86)/Visual Leak Detector/include"
)
set(SOURCE_FILES
  "D:/WilliamL/EnginDeJeu/Homer/Pacman/sources/main.cpp"
  "D:/WilliamL/EnginDeJeu/Homer/TheEngine/includes/Circle.h"
  "D:/WilliamL/EnginDeJeu/Homer/TheEngine/includes/Color.h"
  "D:/WilliamL/EnginDeJeu/Homer/TheEngine/includes/Engine.h"
  "D:/WilliamL/EnginDeJeu/Homer/TheEngine/includes/IGfx.h"
  "D:/WilliamL/EnginDeJeu/Homer/TheEngine/includes/IInput.h"
  "D:/WilliamL/EnginDeJeu/Homer/TheEngine/includes/IShape.h"
  "D:/WilliamL/EnginDeJeu/Homer/TheEngine/includes/SDLGfx.h"
  "D:/WilliamL/EnginDeJeu/Homer/TheEngine/includes/SDLInput.h"
  "D:/WilliamL/EnginDeJeu/Homer/TheEngine/sources/Circle.cpp"
  "D:/WilliamL/EnginDeJeu/Homer/TheEngine/sources/Color.cpp"
  "D:/WilliamL/EnginDeJeu/Homer/TheEngine/sources/Engine.cpp"
  "D:/WilliamL/EnginDeJeu/Homer/TheEngine/sources/IGfx.cpp"
  "D:/WilliamL/EnginDeJeu/Homer/TheEngine/sources/SDLGfx.cpp"
  "D:/WilliamL/EnginDeJeu/Homer/TheEngine/sources/SDLInput.cpp"
)
add_executable(Pacman ${SOURCE_FILES})
target_link_libraries(Pacman
  D:\WilliamL\EnginDeJeu\Homer\sdl\lib\SDL2
  D:\WilliamL\EnginDeJeu\Homer\sdl\lib\SDL2main
  D:\WilliamL\EnginDeJeu\Homer\sdl\lib\SDL2_image
  C:\Program Files (x86)\Visual Leak Detector\lib\Win64\vld
)
