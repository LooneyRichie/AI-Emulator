cmake_minimum_required(VERSION 3.20)
project(SymbolicAIEmulator VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Compiler flags for performance and security
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O3 -march=native -flto")
set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} -g -O0 -DDEBUG")

# Find required packages
find_package(OpenGL REQUIRED)
find_package(glfw3 REQUIRED)
find_package(Eigen3 REQUIRED)

# Optional packages for extended functionality
find_package(OpenCV QUIET)
find_package(onnxruntime QUIET)

# Include directories
include_directories(${CMAKE_SOURCE_DIR}/src)
include_directories(${CMAKE_SOURCE_DIR}/external)

# Source files
set(CORE_SOURCES
    src/core/emulator_engine.cpp
    src/core/neural_cpu.cpp
    src/core/memory_manager.cpp
)

set(MODEL_SOURCES
    src/models/model_loader.cpp
    src/models/transformer_core.cpp
    src/models/attention_engine.cpp
)

set(VISUALIZATION_SOURCES
    src/visualization/token_flow_viz.cpp
    src/visualization/attention_mapper.cpp
    src/visualization/boot_ritual.cpp
)

set(SECURITY_SOURCES
    src/security/sigil_encryption.cpp
    src/security/quantum_keys.cpp
)

# Main executable
add_executable(symbolic_emulator
    src/main.cpp
    ${CORE_SOURCES}
    ${MODEL_SOURCES}
    ${VISUALIZATION_SOURCES}
    ${SECURITY_SOURCES}
)

# Link libraries
target_link_libraries(symbolic_emulator 
    ${OPENGL_LIBRARIES}
    glfw
    Eigen3::Eigen
)

# Optional linking
if(OpenCV_FOUND)
    target_link_libraries(symbolic_emulator ${OpenCV_LIBS})
    target_compile_definitions(symbolic_emulator PRIVATE OPENCV_ENABLED)
endif()

if(onnxruntime_FOUND)
    target_link_libraries(symbolic_emulator onnxruntime)
    target_compile_definitions(symbolic_emulator PRIVATE ONNX_ENABLED)
endif()

# Create directories for build artifacts
file(MAKE_DIRECTORY ${CMAKE_BINARY_DIR}/models)
file(MAKE_DIRECTORY ${CMAKE_BINARY_DIR}/glyphs)
file(MAKE_DIRECTORY ${CMAKE_BINARY_DIR}/rituals)

# Install targets
install(TARGETS symbolic_emulator DESTINATION bin)
install(DIRECTORY assets/ DESTINATION share/symbolic_emulator/)