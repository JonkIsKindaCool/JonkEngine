cmake_minimum_required(VERSION 3.23)
project(JonkEngine)

find_package(SDL2  REQUIRED)
find_package(glm CONFIG REQUIRED)
find_package(OpenAL REQUIRED)

add_library(glad STATIC glad/src/glad.c)
target_include_directories(glad PUBLIC glad/include)

file(GLOB_RECURSE SOURCE_FILES "src/*.cpp")

add_executable(JonkEngine ${SOURCE_FILES})

target_include_directories(JonkEngine PRIVATE
    include
    ${SDL2_INCLUDE_DIRS}
)

target_link_libraries(JonkEngine PRIVATE
    glad
    ${SDL2_LIBRARIES}
    OpenAL::OpenAL
    glm::glm
)

if(WIN32)
    target_link_libraries(JonkEngine dbghelp)
endif()