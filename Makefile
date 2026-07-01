# Space Invaders build wrapper for Windows + MinGW-w64.
#
# The game depends on raylib. CMake fetches and builds raylib with the same
# compiler used for the game, so this project does not require C:\raylib\w64devkit.

CMAKE ?= cmake
BUILD_DIR ?= build
CONFIG ?= Release
GENERATOR ?= MinGW Makefiles
TARGET ?= game

.PHONY: all configure build run clean rebuild

all: build

configure:
	$(CMAKE) -S . -B $(BUILD_DIR) -G "$(GENERATOR)" -DCMAKE_BUILD_TYPE=$(CONFIG)

build: configure
	$(CMAKE) --build $(BUILD_DIR) --config $(CONFIG)

run: build
	$(CMAKE) -E chdir . "$(BUILD_DIR)/$(TARGET).exe"

clean:
	$(CMAKE) -E rm -rf "$(BUILD_DIR)"

rebuild: clean build
