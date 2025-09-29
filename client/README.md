# MOBA Client

This is the client-side application for the MOBA game, featuring a modern UI with OpenGL graphics rendering.

## Features

- **Modern UI System**: Complete UI framework with buttons, healthbars, skillbars, minimap, and more
- **OpenGL Graphics**: Hardware-accelerated 2D rendering
- **GLFW Integration**: Cross-platform window management and input handling
- **Particle Effects**: Visual feedback and effects system
- **Tooltip System**: Interactive help and information display
- **Responsive Design**: UI elements adapt to different screen sizes

## Prerequisites

### Windows
1. **MinGW-w64** or **MSYS2** with GCC/G++ compiler
   - Download from: https://www.mingw-w64.org/
   - Or install via MSYS2: `pacman -S mingw-w64-x86_64-gcc mingw-w64-x86_64-gcc-libs`

2. **GLFW Library**
   - The project includes GLFW in the `external/` directory
   - For Windows, `glfw3.dll` is included in the client directory

3. **OpenGL Development Libraries**
   - Usually included with graphics drivers
   - For development: Install Mesa or similar OpenGL implementation

### Linux/Unix
1. **GCC/G++ Compiler**
   ```bash
   sudo apt-get install build-essential
   ```

2. **GLFW Library**
   ```bash
   sudo apt-get install libglfw3-dev
   ```

3. **OpenGL Development Libraries**
   ```bash
   sudo apt-get install libgl1-mesa-dev
   ```

### macOS
1. **Xcode Command Line Tools**
   ```bash
   xcode-select --install
   ```

2. **GLFW Library**
   ```bash
   brew install glfw
   ```

## Building the Client

### Method 1: Using Makefile (Recommended)

Navigate to the client directory and run:

```bash
cd client

# Build the client
make

# Build with debug symbols
make debug

# Build optimized release version
make release

# Clean build artifacts
make clean

# Build and run
make run

# Show all available targets
make help
```

### Method 2: Using CMake

```bash
cd client

# Create build directory
mkdir build
cd build

# Configure and build
cmake ..
make

# Run the client
./moba_client
```

### Method 3: Manual Compilation

```bash
cd client

# Compile all source files
g++ -std=c++11 -Wall -Wextra -O2 \
    -Iinclude -Iinclude/graphics -Iinclude/ui -Iexternal/glfw/include \
    src/main.cpp \
    src/graphics/*.c \
    src/ui/*.c \
    -lglfw -lGL -lm \
    -o moba_client

# Copy assets
cp -r assets build/
cp glfw3.dll build/  # Windows only
```

## Running the Client

After building, you can run the client:

```bash
# From client directory
./build/moba_client

# Or if using CMake
./build/moba_client
```

The client will open a window with:
- **Minimap**: Top-left corner showing game map
- **Health Bar**: Bottom-left showing player health
- **Skill Bar**: Bottom-right with skill buttons
- **Joystick**: Bottom-left for movement control
- **Ultimate Skill Button**: Bottom-right with radial cooldown

## Testing the Client

### Interactive Testing

1. **Mouse Interaction**: Click on UI elements to test responsiveness
2. **Skill Button**: Click the ultimate skill button to see particle effects
3. **Cooldown System**: Watch the radial cooldown animation
4. **Tooltips**: Hover over UI elements to see tooltips

### Automated Testing

Create a test script to verify functionality:

```bash
# Test script example
#!/bin/bash
echo "Building client..."
make clean && make

if [ $? -eq 0 ]; then
    echo "Build successful!"
    echo "Running client for 5 seconds..."
    timeout 5s ./build/moba_client || echo "Client test completed"
else
    echo "Build failed!"
    exit 1
fi
```

### Performance Testing

Monitor performance metrics:

```bash
# Monitor CPU and memory usage
top -p $(pgrep moba_client)

# Check for memory leaks (Linux)
valgrind --leak-check=full ./build/moba_client
```

## Project Structure

```
client/
├── assets/              # Game assets (textures, sounds, etc.)
├── include/             # Header files
│   ├── graphics/       # Graphics-related headers
│   └── ui/            # UI component headers
├── src/                # Source code
│   ├── graphics/      # OpenGL rendering code
│   ├── ui/           # UI component implementations
│   └── main.cpp      # Main application entry point
├── external/          # Third-party libraries (GLFW)
├── CMakeLists.txt     # CMake build configuration
├── Makefile          # Make build configuration
└── README.md         # This file
```

## Development

### Adding New UI Components

1. Create header file in `include/ui/`
2. Create implementation in `src/ui/`
3. Add to build system (CMakeLists.txt and Makefile)
4. Update UI manager to include new component

### Debugging

Use debug build for development:
```bash
make debug
```

This enables:
- Debug symbols (`-g`)
- Debug macros (`-DDEBUG`)
- Additional warnings

### Asset Management

- Place new textures in `assets/ui/`
- Update texture loading in `main.cpp`
- Ensure assets are copied to build directory

## Troubleshooting

### Common Issues

1. **"GLFW not found"**
   - Install GLFW development library
   - On Windows: Ensure `glfw3.dll` is in the same directory as executable

2. **"OpenGL not found"**
   - Install OpenGL development libraries
   - Update graphics drivers

3. **"Assets not found"**
   - Ensure assets are copied to build directory
   - Check file paths in `main.cpp`

4. **"Permission denied"**
   - On Linux/Unix: `chmod +x build/moba_client`

### Platform-Specific Notes

#### Windows
- Uses `glfw3.dll` for GLFW
- Links against `opengl32` library
- Creates `.exe` executables

#### Linux/Unix
- Links against `GL` and `glfw` libraries
- May need X11 development libraries
- Creates executable files without extension

#### macOS
- Uses system OpenGL framework
- May need to install GLFW via Homebrew

## Contributing

1. Follow the existing code style
2. Add new features to appropriate directories
3. Update build system when adding new files
4. Test on multiple platforms
5. Update documentation for new features

## License

This client is part of the MOBA game project. See the main project license for details.
