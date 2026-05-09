cmake_minimum_required(VERSION 3.16)
project(M2_Atividade_Vivencial_Bruna_Chies LANGUAGES CXX C)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ---------------------------------------------------------------------------
# Dependências do sistema
# ---------------------------------------------------------------------------
find_package(OpenGL REQUIRED)
find_package(glfw3  REQUIRED)   # brew install glfw
find_package(GLEW   REQUIRED)   # brew install glew
find_package(glm    REQUIRED)   # brew install glm

# ---------------------------------------------------------------------------
# Executável
# ---------------------------------------------------------------------------
add_executable(triangulos
    src/main.cpp
)

target_include_directories(triangulos PRIVATE src)

target_link_libraries(triangulos PRIVATE
    OpenGL::GL
    glfw
    GLEW::GLEW
    glm::glm
)

if(APPLE)
    target_link_libraries(triangulos PRIVATE "-framework OpenGL" "-framework Cocoa" "-framework IOKit")
endif()
