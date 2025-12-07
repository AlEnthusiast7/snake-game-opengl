cmake_minimum_required(VERSION 3.26.0)
project(snakeGame VERSION 1.0.0)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


add_executable(snakeGame
	src/main.cpp
	lib/glad/src/glad.c
	src/shader.cpp
	src/stb_image.cpp
	src/texture.cpp
	src/snake.cpp
	src/fruit.cpp
	src/game.cpp
)


target_include_directories(snakeGame PRIVATE 
	"${CMAKE_CURRENT_SOURCE_DIR}/lib/glad/include"
	"${CMAKE_CURRENT_SOURCE_DIR}/lib/glfw/include"
	"${CMAKE_CURRENT_SOURCE_DIR}/src"
	"${CMAKE_CURRENT_SOURCE_DIR}/lib/"
)

find_package(OpenGL REQUIRED)

target_link_libraries(snakeGame PRIVATE 
	"${CMAKE_CURRENT_SOURCE_DIR}/lib/glfw/lib-mingw-w64/libglfw3.a"
	OpenGL::GL
)

set(ASSET_DIR ${CMAKE_SOURCE_DIR}/assets)
set(SHADER_DIR ${CMAKE_SOURCE_DIR}/shaders)

set(D_ASSET_DIR ${CMAKE_BINARY_DIR}/assets)
set(D_SHADER_DIR ${CMAKE_BINARY_DIR}/shaders)

add_custom_command(
	TARGET snakeGame POST_BUILD
	COMMAND ${CMAKE_COMMAND} -E copy_directory "${ASSET_DIR}" "${D_ASSET_DIR}"
	COMMAND ${CMAKE_COMMAND} -E copy_directoy "${SHADER_DIR}" "${D_SHADER_DIR}"
	COMMENT "Copying resources to build directory..."
	)
