#!/bin/bash

# Build script for Symbolic AI Emulator
# Handles dependencies, compilation, and installation

set -e  # Exit on any error

# Colors for output
RED='\033[0;31m'
GREEN='\033[0;32m'
BLUE='\033[0;34m'
YELLOW='\033[1;33m'
PURPLE='\033[0;35m'
NC='\033[0m' # No Color

# Configuration
PROJECT_NAME="SymbolicAIEmulator"
BUILD_TYPE=${1:-Release}  # Default to Release build
JOBS=${2:-$(nproc)}       # Use all CPU cores by default
INSTALL_DEPS=${INSTALL_DEPS:-true}

echo -e "${BLUE}"
echo "════════════════════════════════════════════════════════════════"
echo "  🧠 Symbolic AI Emulator Build System"
echo "  Building the first true neural emulation engine"
echo "════════════════════════════════════════════════════════════════"
echo -e "${NC}"

# Print build configuration
echo -e "${YELLOW}📋 Build Configuration:${NC}"
echo "   Project: $PROJECT_NAME"
echo "   Build Type: $BUILD_TYPE"
echo "   Parallel Jobs: $JOBS"
echo "   Install Dependencies: $INSTALL_DEPS"
echo ""

# Function to check if a command exists
command_exists() {
    command -v "$1" >/dev/null 2>&1
}

# Function to install system dependencies
install_dependencies() {
    echo -e "${BLUE}📦 Installing system dependencies...${NC}"
    
    if command_exists apt-get; then
        # Ubuntu/Debian
        sudo apt-get update
        sudo apt-get install -y \
            cmake \
            build-essential \
            libgl1-mesa-dev \
            libglfw3-dev \
            libeigen3-dev \
            libopencv-dev \
            pkg-config \
            git
            
    elif command_exists pacman; then
        # Arch Linux
        sudo pacman -S --noconfirm \
            cmake \
            base-devel \
            mesa \
            glfw-x11 \
            eigen \
            opencv \
            pkgconf \
            git
            
    elif command_exists yum; then
        # RHEL/CentOS/Fedora
        sudo yum install -y \
            cmake \
            gcc-c++ \
            mesa-libGL-devel \
            glfw-devel \
            eigen3-devel \
            opencv-devel \
            pkgconfig \
            git
            
    else
        echo -e "${RED}❌ Unsupported package manager. Please install dependencies manually:${NC}"
        echo "   - CMake (>= 3.20)"
        echo "   - C++20 compatible compiler (GCC 10+ or Clang 12+)"
        echo "   - OpenGL development libraries"
        echo "   - GLFW3 development libraries"
        echo "   - Eigen3 development libraries"
        echo "   - OpenCV development libraries (optional)"
        exit 1
    fi
    
    echo -e "${GREEN}✅ System dependencies installed${NC}"
}

# Function to check CMake version
check_cmake() {
    if ! command_exists cmake; then
        echo -e "${RED}❌ CMake not found. Installing dependencies...${NC}"
        install_dependencies
    fi
    
    CMAKE_VERSION=$(cmake --version | head -n1 | cut -d' ' -f3)
    CMAKE_MAJOR=$(echo $CMAKE_VERSION | cut -d'.' -f1)
    CMAKE_MINOR=$(echo $CMAKE_VERSION | cut -d'.' -f2)
    
    if [ "$CMAKE_MAJOR" -lt 3 ] || ([ "$CMAKE_MAJOR" -eq 3 ] && [ "$CMAKE_MINOR" -lt 20 ]); then
        echo -e "${RED}❌ CMake version $CMAKE_VERSION is too old. Minimum required: 3.20${NC}"
        exit 1
    fi
    
    echo -e "${GREEN}✅ CMake version $CMAKE_VERSION detected${NC}"
}

# Function to check compiler
check_compiler() {
    if command_exists g++; then
        GCC_VERSION=$(g++ --version | head -n1 | grep -oE '[0-9]+\.[0-9]+' | head -1)
        GCC_MAJOR=$(echo $GCC_VERSION | cut -d'.' -f1)
        
        if [ "$GCC_MAJOR" -ge 10 ]; then
            echo -e "${GREEN}✅ GCC $GCC_VERSION detected (C++20 compatible)${NC}"
            export CXX=g++
            export CC=gcc
        else
            echo -e "${YELLOW}⚠️  GCC $GCC_VERSION may not fully support C++20${NC}"
        fi
        
    elif command_exists clang++; then
        CLANG_VERSION=$(clang++ --version | head -n1 | grep -oE '[0-9]+\.[0-9]+' | head -1)
        CLANG_MAJOR=$(echo $CLANG_VERSION | cut -d'.' -f1)
        
        if [ "$CLANG_MAJOR" -ge 12 ]; then
            echo -e "${GREEN}✅ Clang $CLANG_VERSION detected (C++20 compatible)${NC}"
            export CXX=clang++
            export CC=clang
        else
            echo -e "${YELLOW}⚠️  Clang $CLANG_VERSION may not fully support C++20${NC}"
        fi
        
    else
        echo -e "${RED}❌ No compatible C++ compiler found${NC}"
        exit 1
    fi
}

# Main build function
build_project() {
    echo -e "${BLUE}🔨 Building $PROJECT_NAME...${NC}"
    
    # Create build directory
    BUILD_DIR="build_$BUILD_TYPE"
    mkdir -p "$BUILD_DIR"
    cd "$BUILD_DIR"
    
    # Configure with CMake
    echo -e "${PURPLE}⚙️  Configuring with CMake...${NC}"
    cmake .. \
        -DCMAKE_BUILD_TYPE="$BUILD_TYPE" \
        -DCMAKE_EXPORT_COMPILE_COMMANDS=ON \
        -DCMAKE_INSTALL_PREFIX="/usr/local"
    
    # Build the project
    echo -e "${PURPLE}🏗️  Compiling source code...${NC}"
    make -j"$JOBS"
    
    echo -e "${GREEN}✅ Build completed successfully!${NC}"
    
    # Show build artifacts
    echo ""
    echo -e "${YELLOW}📁 Build artifacts:${NC}"
    ls -la symbolic_emulator 2>/dev/null || echo "   No executable found"
    
    cd ..
}

# Function to run tests (placeholder for future implementation)
run_tests() {
    echo -e "${BLUE}🧪 Running tests...${NC}"
    
    # TODO: Implement test suite
    echo -e "${YELLOW}⚠️  Test suite not yet implemented${NC}"
}

# Function to install the built binary
install_binary() {
    echo -e "${BLUE}📥 Installing binary...${NC}"
    
    if [ -f "build_$BUILD_TYPE/symbolic_emulator" ]; then
        sudo cp "build_$BUILD_TYPE/symbolic_emulator" /usr/local/bin/
        sudo chmod +x /usr/local/bin/symbolic_emulator
        
        # Install assets
        sudo mkdir -p /usr/local/share/symbolic_emulator
        sudo cp -r assets/* /usr/local/share/symbolic_emulator/
        
        echo -e "${GREEN}✅ Installation completed!${NC}"
        echo -e "${GREEN}   Executable: /usr/local/bin/symbolic_emulator${NC}"
        echo -e "${GREEN}   Assets: /usr/local/share/symbolic_emulator/${NC}"
    else
        echo -e "${RED}❌ Build artifact not found. Build first with: ./build.sh${NC}"
        exit 1
    fi
}

# Function to clean build artifacts
clean_build() {
    echo -e "${BLUE}🧹 Cleaning build artifacts...${NC}"
    
    rm -rf build_*
    rm -f compile_commands.json
    
    echo -e "${GREEN}✅ Clean completed${NC}"
}

# Function to show usage
show_help() {
    echo "Usage: $0 [BUILD_TYPE] [JOBS] [COMMAND]"
    echo ""
    echo "BUILD_TYPE:"
    echo "  Release (default) - Optimized build"
    echo "  Debug            - Debug build with symbols"
    echo "  RelWithDebInfo   - Optimized build with debug symbols"
    echo ""
    echo "JOBS:"
    echo "  Number of parallel build jobs (default: $(nproc))"
    echo ""
    echo "COMMANDS:"
    echo "  build (default)  - Build the project"
    echo "  install         - Install built binary to system"
    echo "  test           - Run test suite"
    echo "  clean          - Clean build artifacts"
    echo "  deps           - Install system dependencies only"
    echo "  help           - Show this help"
    echo ""
    echo "Environment variables:"
    echo "  INSTALL_DEPS=false  - Skip dependency installation"
    echo ""
    echo "Examples:"
    echo "  $0                    # Release build with all cores"
    echo "  $0 Debug             # Debug build"  
    echo "  $0 Release 4         # Release build with 4 jobs"
    echo "  $0 Release 8 install # Build and install"
    echo "  INSTALL_DEPS=false $0 # Build without installing deps"
}

# Main execution
case "${3:-build}" in
    "build")
        if [ "$INSTALL_DEPS" = "true" ]; then
            install_dependencies
        fi
        check_cmake
        check_compiler
        build_project
        echo ""
        echo -e "${GREEN}🎉 Build completed! Run with: ./build_$BUILD_TYPE/symbolic_emulator${NC}"
        ;;
    "install")
        install_binary
        ;;
    "test")
        run_tests
        ;;
    "clean")
        clean_build
        ;;
    "deps")
        install_dependencies
        ;;
    "help")
        show_help
        ;;
    *)
        echo -e "${RED}❌ Unknown command: ${3}${NC}"
        show_help
        exit 1
        ;;
esac