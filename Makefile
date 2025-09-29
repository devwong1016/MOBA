# MOBA Game Makefile
# Supports building server and client components

# Compiler settings
CC = gcc
CXX = g++
CFLAGS = -Wall -Wextra -std=c99 -O2
CXXFLAGS = -Wall -Wextra -std=c++11 -O2
LDFLAGS =

# Platform detection
ifeq ($(OS),Windows_NT)
    PLATFORM = windows
    EXE_EXT = .exe
    LDFLAGS += -lws2_32 -lwinmm
else
    PLATFORM = unix
    EXE_EXT =
    LDFLAGS += -lm
endif

# Directories
SERVER_DIR = server
CLIENT_DIR = client
SHARED_DIR = shared
BUILD_DIR = build

# Source files
SERVER_SOURCES = \
                 $(SERVER_DIR)/modules/main.c \
                 $(SERVER_DIR)/modules/ai.c \
                 $(SERVER_DIR)/modules/buffs.c \
                 $(SERVER_DIR)/modules/config.c \
                 $(SERVER_DIR)/modules/game.c \
                 $(SERVER_DIR)/modules/items.c \
                 $(SERVER_DIR)/modules/logging.c \
                 $(SERVER_DIR)/modules/network.c \
                 $(SERVER_DIR)/modules/obstacle.c \
                 $(SERVER_DIR)/modules/player.c \
                 $(SERVER_DIR)/modules/neutrals.c \
                 $(SERVER_DIR)/modules/matchmaking.c

SHARED_SOURCES = $(SHARED_DIR)/src/callbacks.c \
                 $(SHARED_DIR)/src/compress.c \
                 $(SHARED_DIR)/src/hero.c \
                 $(SHARED_DIR)/src/host.c \
                 $(SHARED_DIR)/src/list.c \
                 $(SHARED_DIR)/src/packet.c \
                 $(SHARED_DIR)/src/peer.c \
                 $(SHARED_DIR)/src/protocol.c

# Platform-specific shared sources
ifeq ($(PLATFORM),windows)
    SHARED_SOURCES += $(SHARED_DIR)/src/win32.c
else
    SHARED_SOURCES += $(SHARED_DIR)/src/unix.c
endif

# Object files
SERVER_OBJECTS = $(SERVER_SOURCES:.c=.o)
SHARED_OBJECTS = $(SHARED_SOURCES:.c=.o)

# Include directories
INCLUDES = -I$(SERVER_DIR)/include \
           -I$(SHARED_DIR)/include

# Targets
.PHONY: all clean server client shared

# Default target
all: server client

# Build server
server: $(BUILD_DIR) $(BUILD_DIR)/server$(EXE_EXT)

$(BUILD_DIR)/server$(EXE_EXT): $(SERVER_OBJECTS) $(SHARED_OBJECTS)
	$(CC) $(CFLAGS) $(INCLUDES) -o $@ $^ $(LDFLAGS)

# Build client
client:
	@echo "Building client..."
	@cd $(CLIENT_DIR) && $(MAKE)

# Build shared library (optional)
shared: $(BUILD_DIR) $(BUILD_DIR)/libmoba.a

$(BUILD_DIR)/libmoba.a: $(SHARED_OBJECTS)
	ar rcs $@ $^

# Create build directory
$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

# Compile server source files
$(SERVER_DIR)/%.o: $(SERVER_DIR)/%.c
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

# Compile shared source files
$(SHARED_DIR)/src/%.o: $(SHARED_DIR)/src/%.c
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

# Clean build artifacts
clean:
	rm -rf $(BUILD_DIR)
ifeq ($(PLATFORM),windows)
	powershell -Command "Get-ChildItem -Recurse -Filter '*.o' | Remove-Item -Force"
	powershell -Command "Get-ChildItem -Recurse -Filter '*.a' | Where-Object { $_.Name -notlike '*glfw*' } | Remove-Item -Force"
	powershell -Command "Get-ChildItem -Recurse -Filter '*$(EXE_EXT)' | Remove-Item -Force"
else
	find . -name "*.o" -delete
	find . -name "*.a" -not -name "*glfw*" -delete
	find . -name "*$(EXE_EXT)" -delete
endif
	@echo "Note: GLFW libraries preserved in client/external/glfw/lib-mingw-w64/"

# Install dependencies (for development)
install-deps:
ifeq ($(PLATFORM),windows)
	@echo "Please install ENet library for Windows"
	@echo "You can download it from: https://github.com/lsalzman/enet"
else
	@echo "Installing dependencies for Unix/Linux..."
	sudo apt-get update
	sudo apt-get install -y libenet-dev
endif

# Development targets
debug: CFLAGS += -g -DDEBUG
debug: server

release: CFLAGS += -DNDEBUG
release: server

# Run server
run: server
	./$(BUILD_DIR)/server$(EXE_EXT)

# Help target
help:
	@echo "Available targets:"
	@echo "  all          - Build server and client (default)"
	@echo "  server       - Build server executable"
	@echo "  client       - Build client executable"
	@echo "  shared       - Build shared library"
	@echo "  debug        - Build with debug symbols"
	@echo "  release      - Build optimized release version"
	@echo "  clean        - Remove build artifacts"
	@echo "  install-deps - Install dependencies"
	@echo "  run          - Build and run server"
	@echo "  help         - Show this help message" 