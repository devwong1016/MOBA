# MOBA Game Build System

This document explains how to build the MOBA game server using the provided build system.

## Prerequisites

### Windows
1. **MinGW-w64** or **MSYS2** with GCC compiler
   - Download from: https://www.mingw-w64.org/
   - Or install via MSYS2: `pacman -S mingw-w64-x86_64-gcc`

2. **ENet Library**
   - Download from: https://github.com/lsalzman/enet
   - Or install via MSYS2: `pacman -S mingw-w64-x86_64-enet`

### Linux/Unix
1. **GCC Compiler**
   ```bash
   sudo apt-get install build-essential
   ```

2. **ENet Library**
   ```bash
   sudo apt-get install libenet-dev
   ```

## Building the Project

### Using Makefile (Recommended)

The project includes a comprehensive Makefile that handles all build tasks automatically.

#### Basic Commands

```bash
# Build the server (default)
make

# Build with debug symbols
make debug

# Build optimized release version
make release

# Clean build artifacts
make clean

# Show all available targets
make help
```

#### Advanced Commands

```bash
# Build only the server
make server

# Build shared library
make shared

# Build and run server
make run

# Install dependencies (Linux/Unix only)
make install-deps
```

### Using Windows Batch File

If you don't have `make` installed on Windows, you can use the provided `build.bat` file:

```cmd
# Build the server
build.bat
```

The batch file will:
- Check for required tools (gcc, ENet)
- Compile all source files
- Link the executable
- Provide helpful error messages if something is missing

## Project Structure

```
MOBA/
├── Makefile          # Main build configuration
├── build.bat         # Windows build script
├── BUILD.md          # This file
├── server/           # Server source code
│   ├── main.c       # Server entry point
│   ├── modules/     # Server modules
│   └── include/     # Server headers
├── shared/          # Shared networking code
│   ├── src/         # ENet implementation
│   └── include/     # Shared headers
└── client/          # Client code (placeholder)
```

## Build Output

The build system creates a `build/` directory containing:
- `server.exe` (Windows) or `server` (Unix) - The main server executable
- `*.o` files - Compiled object files
- `libmoba.a` - Shared library (if built with `make shared`)

## Troubleshooting

### Common Issues

1. **"gcc not found"**
   - Install MinGW-w64 or MSYS2 on Windows
   - Install build-essential on Linux

2. **"ENet library not found"**
   - Download and install ENet library
   - On Linux: `sudo apt-get install libenet-dev`
   - On Windows: Download from GitHub and add to PATH

3. **"Permission denied"**
   - On Linux/Unix, you may need to run `chmod +x build/server`

4. **"Missing header files"**
   - Ensure all include directories are properly set
   - Check that all source files are in the correct locations

### Platform-Specific Notes

#### Windows
- Uses `win32.c` for platform-specific networking
- Links against `ws2_32` and `winmm` libraries
- Creates `.exe` executables

#### Linux/Unix
- Uses `unix.c` for platform-specific networking
- Links against `m` (math) library
- Creates executable files without extension

## Development

### Adding New Modules

1. Create your module files in `server/modules/`
2. Create header files in `server/include/`
3. Add the source files to `SERVER_SOURCES` in the Makefile
4. Add the header include to `main.c`

### Debugging

Use the debug target for development:
```bash
make debug
```

This enables:
- Debug symbols (`-g`)
- Debug macros (`-DDEBUG`)
- Additional warnings

### Release Build

For production builds:
```bash
make release
```

This enables:
- Optimizations (`-O2`)
- No debug symbols (`-DNDEBUG`)

## Dependencies

The project depends on:
- **ENet**: Reliable UDP networking library
- **Windows API**: For Windows-specific functionality
- **Standard C Library**: For basic functionality

## License

This build system is part of the MOBA game project. See the main project license for details. 