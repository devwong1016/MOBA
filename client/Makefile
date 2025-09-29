# MOBA Client Makefile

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
    LDFLAGS += -lopengl32 -lgdi32 -luser32 -lkernel32
    GLFW_LIB = external/glfw/lib-mingw-w64/libglfw3.a
else
    PLATFORM = unix
    EXE_EXT =
    LDFLAGS += -lGL -lglfw
    GLFW_LIB = -lglfw
endif

# Directories
CLIENT_DIR = .
BUILD_DIR = build
SRC_DIR = src
INCLUDE_DIR = include

# Source files
CLIENT_SOURCES = \
    $(SRC_DIR)/main.cpp \
    $(SRC_DIR)/game_map.c \
    $(SRC_DIR)/game/hero.c \
    $(SRC_DIR)/game/enemy.c \
    $(SRC_DIR)/core/assets.c \
    $(SRC_DIR)/input/input.c \
    $(SRC_DIR)/graphics/renderer_2d.c \
    $(SRC_DIR)/graphics/texture.c \
    $(SRC_DIR)/graphics/font.c \
    $(SRC_DIR)/graphics/eimg.c \
    $(SRC_DIR)/ui/ui_element.c \
    $(SRC_DIR)/ui/ui_manager.c \
    $(SRC_DIR)/ui/button.c \
    $(SRC_DIR)/ui/joystick.c \
    $(SRC_DIR)/ui/healthbar.c \
    $(SRC_DIR)/ui/skillbar.c \
    $(SRC_DIR)/ui/minimap.c \
    $(SRC_DIR)/ui/tooltip.c \
    $(SRC_DIR)/ui/particle.c \
    $(SRC_DIR)/ui/theme.c \
    $(SRC_DIR)/ui/timer.c \
    $(SRC_DIR)/ui/sound.c \
    $(SRC_DIR)/ui/anim.c \
    $(SRC_DIR)/ui/chatbox.c \
    $(SRC_DIR)/ui/scoreboard.c \
    $(SRC_DIR)/ui/notification.c

# Object files
CLIENT_OBJECTS = $(CLIENT_SOURCES:.c=.o)
CLIENT_OBJECTS := $(CLIENT_OBJECTS:.cpp=.o)

# Include directories
INCLUDES = -I$(INCLUDE_DIR) \
           -I$(INCLUDE_DIR)/graphics \
           -I$(INCLUDE_DIR)/ui \
           -Iexternal/glfw/include \
           -Iexternal

# Targets
.PHONY: all clean client debug release run help

# Default target
all: client

# Build client
client: $(BUILD_DIR) $(BUILD_DIR)/moba_client$(EXE_EXT)

$(BUILD_DIR)/moba_client$(EXE_EXT): $(CLIENT_OBJECTS)
	$(CXX) $(CXXFLAGS) $(INCLUDES) -o $@ $^ $(GLFW_LIB) $(LDFLAGS) -lm

# Create build directory
$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)
	cp -r assets $(BUILD_DIR)/
ifeq ($(PLATFORM),windows)
	cp glfw3.dll $(BUILD_DIR)/ 2>/dev/null || true
endif

# Compile C source files (including subdirectories)
%.o: %.c
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

# Compile C++ source files (including subdirectories)
%.o: %.cpp
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

# Clean build artifacts
clean:
	rm -rf $(BUILD_DIR)
ifeq ($(PLATFORM),windows)
	powershell -Command "Get-ChildItem -Recurse -Filter '*.o' | Remove-Item -Force"
	powershell -Command "Get-ChildItem -Recurse -Filter '*$(EXE_EXT)' | Remove-Item -Force"
else
	find . -name "*.o" -delete
	find . -name "*$(EXE_EXT)" -delete
endif
	@echo "Note: GLFW libraries preserved in external/glfw/lib-mingw-w64/"

# Development targets
debug: CFLAGS += -g -DDEBUG
debug: CXXFLAGS += -g -DDEBUG
debug: client

release: CFLAGS += -DNDEBUG
release: CXXFLAGS += -DNDEBUG
release: client

# Run client
run: client
	./$(BUILD_DIR)/moba_client$(EXE_EXT)

# Help target
help:
	@echo "Available targets:"
	@echo "  all          - Build client (default)"
	@echo "  client       - Build client executable"
	@echo "  debug        - Build with debug symbols"
	@echo "  release      - Build optimized release version"
	@echo "  clean        - Remove build artifacts"
	@echo "  run          - Build and run client"
	@echo "  help         - Show this help message" 