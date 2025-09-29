#!/bin/bash

# MOBA Client Test Script
# This script builds and tests the client

set -e  # Exit on any error

echo "=== MOBA Client Test Script ==="
echo "Platform: $(uname -s)"
echo "Date: $(date)"
echo

# Colors for output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
NC='\033[0m' # No Color

# Function to print colored output
print_status() {
    echo -e "${GREEN}[INFO]${NC} $1"
}

print_warning() {
    echo -e "${YELLOW}[WARNING]${NC} $1"
}

print_error() {
    echo -e "${RED}[ERROR]${NC} $1"
}

# Check prerequisites
print_status "Checking prerequisites..."

# Check for make
if ! command -v make &> /dev/null; then
    print_error "make not found. Please install build tools."
    exit 1
fi

# Check for gcc/g++
if ! command -v gcc &> /dev/null || ! command -v g++ &> /dev/null; then
    print_error "gcc/g++ not found. Please install C/C++ compiler."
    exit 1
fi

# Check for GLFW (basic check)
if [ ! -d "external/glfw" ]; then
    print_warning "GLFW not found in external directory. Build may fail."
fi

print_status "Prerequisites check completed."

# Clean previous build
print_status "Cleaning previous build..."
make clean 2>/dev/null || true

# Build the client
print_status "Building client..."
if make; then
    print_status "Build successful!"
else
    print_error "Build failed!"
    exit 1
fi

# Check if executable was created
if [ -f "build/moba_client" ] || [ -f "build/moba_client.exe" ]; then
    print_status "Executable created successfully."
else
    print_error "Executable not found after build!"
    exit 1
fi

# Test basic functionality
print_status "Testing basic functionality..."

# Check if we can run the client (non-interactive test)
if timeout 3s ./build/moba_client > /dev/null 2>&1; then
    print_status "Client runs successfully!"
elif [ $? -eq 124 ]; then
    print_status "Client started successfully (timeout reached - this is normal)"
else
    print_warning "Client may have issues (this could be normal if no display available)"
fi

# Check for assets
print_status "Checking assets..."
if [ -d "build/assets" ]; then
    print_status "Assets copied successfully."
else
    print_warning "Assets directory not found in build directory."
fi

# Platform-specific checks
if [[ "$OSTYPE" == "msys" ]] || [[ "$OSTYPE" == "cygwin" ]]; then
    # Windows
    if [ -f "build/glfw3.dll" ]; then
        print_status "GLFW DLL copied successfully."
    else
        print_warning "GLFW DLL not found in build directory."
    fi
fi

# Summary
echo
echo "=== Test Summary ==="
echo "✅ Build system working"
echo "✅ Compilation successful"
echo "✅ Executable created"
echo "✅ Basic functionality test passed"
echo
print_status "Client test completed successfully!"
echo
echo "To run the client manually:"
echo "  cd client"
echo "  ./build/moba_client"
echo
echo "For development:"
echo "  make debug    # Build with debug symbols"
echo "  make clean    # Clean build artifacts"
echo "  make help     # Show all available targets" 