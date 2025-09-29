# MOBA Game - Quick Start Guide

This guide will help you get the MOBA game up and running quickly.

## Prerequisites

### Windows
- **MinGW-w64** or **MSYS2** with GCC/G++ compiler
- **GLFW Library** (included in project)
- **OpenGL Development Libraries**

### Linux/Unix
- **GCC/G++ Compiler**: `sudo apt-get install build-essential`
- **GLFW Library**: `sudo apt-get install libglfw3-dev`
- **OpenGL Libraries**: `sudo apt-get install libgl1-mesa-dev`

### macOS
- **Xcode Command Line Tools**: `xcode-select --install`
- **GLFW Library**: `brew install glfw`

## Quick Build

### Build Everything (Server + Client)

```bash
# From the project root
make all
```

This will build both the server and client components.

### Build Individual Components

```bash
# Build only the server
make server

# Build only the client
make client

# Build shared library
make shared
```

## Testing

### Test the Server

```bash
# Build and run server
make run

# Or run manually
./build/server
```

### Test the Client

```bash
# Navigate to client directory
cd client

# Build and test client
make run

# Or run manually
./build/moba_client
```

### Automated Testing

```bash
# Test client (Linux/Unix)
cd client
./test_client.sh

# Test client (Windows)
cd client
test_client.bat
```

## Development

### Debug Builds

```bash
# Debug build for server
make debug

# Debug build for client
cd client
make debug
```

### Clean Builds

```bash
# Clean everything
make clean

# Clean client only
cd client
make clean
```

## Project Structure

```
MOBA/
├── server/           # Server-side game logic
├── client/           # Client-side UI and graphics
├── shared/           # Shared networking code
├── Makefile         # Main build configuration
├── build.bat        # Windows build script
└── BUILD.md         # Detailed build documentation
```

## Running the Game

1. **Start the Server**:
   ```bash
   make run
   ```

2. **Start the Client**:
   ```bash
   cd client
   make run
   ```

3. **Interact with the UI**:
   - Click on UI elements to test responsiveness
   - Use the joystick for movement
   - Click skill buttons to see effects
   - Hover over elements to see tooltips

## Troubleshooting

### Common Issues

1. **"make not found"**
   - Install build tools (MinGW, MSYS2, or build-essential)

2. **"GLFW not found"**
   - Install GLFW development library
   - On Windows: Ensure `glfw3.dll` is present

3. **"OpenGL not found"**
   - Install OpenGL development libraries
   - Update graphics drivers

4. **"Permission denied"**
   - On Linux/Unix: `chmod +x build/server` and `chmod +x client/build/moba_client`

### Platform-Specific Notes

#### Windows
- Uses `glfw3.dll` for GLFW
- Creates `.exe` executables
- May need to run as administrator for network features

#### Linux/Unix
- Links against `GL` and `glfw` libraries
- May need X11 development libraries
- Creates executable files without extension

#### macOS
- Uses system OpenGL framework
- May need to install GLFW via Homebrew

## Next Steps

1. **Read the Documentation**:
   - `BUILD.md` - Detailed build instructions
   - `client/README.md` - Client-specific documentation
   - `server/README.md` - Server-specific documentation

2. **Explore the Code**:
   - `server/modules/` - Server game logic
   - `client/src/` - Client UI and graphics
   - `shared/src/` - Networking code

3. **Modify and Extend**:
   - Add new UI components in `client/src/ui/`
   - Add game features in `server/modules/`
   - Update build system when adding files

## Support

If you encounter issues:

1. Check the troubleshooting section above
2. Review the detailed documentation in `BUILD.md`
3. Ensure all prerequisites are installed
4. Try a clean build: `make clean && make all`

## License

This project is part of the MOBA game development. See the main project license for details. 