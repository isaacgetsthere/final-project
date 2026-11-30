cmake_minimum_required(VERSION 3.20)
project(FinalProject LANGUAGES CXX)

# Match the C++ standard used by the old Visual Studio project (stdcpp20).
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Catch every .cpp and .hpp so new files are picked up automatically.
file(GLOB_RECURSE FINAL_PROJECT_SOURCES CONFIGURE_DEPENDS
   "${CMAKE_CURRENT_SOURCE_DIR}/final project/*.cpp"
)
file(GLOB_RECURSE FINAL_PROJECT_HEADERS CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/include/*.hpp"
)

add_executable(FinalProject ${FINAL_PROJECT_SOURCES} ${FINAL_PROJECT_HEADERS})

target_include_directories(FinalProject PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/include")

# Keep the real folder layout in IDE projects, including Visual Studio.
source_group(TREE "${CMAKE_CURRENT_SOURCE_DIR}" FILES ${FINAL_PROJECT_SOURCES} ${FINAL_PROJECT_HEADERS})

# Make this the startup project in a generated Visual Studio solution and run
# it from the repository root in the VS debugger.
set_property(DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}" PROPERTY VS_STARTUP_PROJECT FinalProject)
set_target_properties(FinalProject PROPERTIES
    VS_DEBUGGER_WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
)
