# Makefile for DX9-Cheat-Base with MinGW
# Usage: make

# Compiler and tools
CXX = g++
CC = gcc
WINDRES = windres
RM = del /Q
MKDIR = mkdir

# Directories
BUILD_DIR = build
OBJ_DIR = $(BUILD_DIR)/obj
BIN_DIR = $(BUILD_DIR)/bin

# Source files
CPP_SOURCES = D3D.cpp EntryPoint.cpp GlobalVars.cpp Hacks.cpp SDK.cpp Utils.cpp
C_SOURCES = Libs/MinHook/buffer.c Libs/MinHook/hook.c Libs/MinHook/trampoline.c Libs/MinHook/hde/hde32.c Libs/MinHook/hde/hde64.c

# Object files
CPP_OBJECTS = $(CPP_SOURCES:%.cpp=$(OBJ_DIR)/%.o)
C_OBJECTS = $(C_SOURCES:%.c=$(OBJ_DIR)/%.o)
ALL_OBJECTS = $(CPP_OBJECTS) $(C_OBJECTS)

# Output DLL
TARGET = $(BIN_DIR)/DX9-Cheat-Base.dll

# Compiler flags
CXXFLAGS = -std=c++20 -O2 -Wall -Wextra -fpermissive
CFLAGS = -O2 -Wall
LDFLAGS = -shared -static-libgcc -static-libstdc++ -Wl,--subsystem,windows

# Libraries
LIBS = -ld3d9 -ld3dx9 -lpsapi

# DirectX SDK paths (adjust if needed)
DXSDK_PATH ?= D:/Microsoft DirectX SDK (June 2010)
INCLUDES = -I"$(DXSDK_PATH)/Include" -I.
LIBPATHS = -L"$(DXSDK_PATH)/Lib/x64"

# Default target
all: $(TARGET)

# Create directories
$(OBJ_DIR):
	@if not exist "$(OBJ_DIR)" $(MKDIR) "$(OBJ_DIR)"
	@if not exist "$(OBJ_DIR)/Libs/MinHook" $(MKDIR) "$(OBJ_DIR)/Libs/MinHook"
	@if not exist "$(OBJ_DIR)/Libs/MinHook/hde" $(MKDIR) "$(OBJ_DIR)/Libs/MinHook/hde"
	@if not exist "$(BIN_DIR)" $(MKDIR) "$(BIN_DIR)"

# Compile C++ files
$(OBJ_DIR)/%.o: %.cpp | $(OBJ_DIR)
	@echo Compiling $<...
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

# Compile C files
$(OBJ_DIR)/%.o: %.c | $(OBJ_DIR)
	@echo Compiling $<...
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

# Link DLL
$(TARGET): $(ALL_OBJECTS) | $(OBJ_DIR)
	@echo Linking $(TARGET)...
	$(CXX) $(LDFLAGS) $(LIBPATHS) -o $@ $(ALL_OBJECTS) $(LIBS)
	@echo Build complete! DLL: $(TARGET)

# Clean
clean:
	@if exist "$(BUILD_DIR)" rmdir /s /q "$(BUILD_DIR)"
	@echo Clean complete.

.PHONY: all clean

