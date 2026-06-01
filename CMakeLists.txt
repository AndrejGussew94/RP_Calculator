cmake_minimum_required(VERSION 3.15)
project(RP_Calculator)

set(CMAKE_CXX_STANDARD 23)

find_package(imgui CONFIG REQUIRED)
find_package(glfw3 CONFIG REQUIRED)
find_package(glad CONFIG REQUIRED)
find_package(nlohmann_json CONFIG REQUIRED)
find_package(fmt CONFIG REQUIRED)

#find_path(PORTABLE_FILE_DIALOGS_INCLUDE_DIRS "portable-file-dialogs.h")


file(GLOB_RECURSE SOURCES "src/*.cpp")

set(Calc_SOURCES
    src/Font.h
)

add_executable(RP_Calculator ${SOURCES})

target_include_directories(RP_Calculator PRIVATE ${PORTABLE_FILE_DIALOGS_INCLUDE_DIRS})

target_link_libraries(RP_Calculator PRIVATE 
    imgui::imgui 
    glfw 
    glad::glad
    nlohmann_json::nlohmann_json
    fmt::fmt
)