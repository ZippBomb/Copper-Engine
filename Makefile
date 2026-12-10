SYSTEM = linux
CONFIGURATION = Debug
BUILD_NAME = $(SYSTEM)-x86_64-$(CONFIGURATION)

BUILD_DIR = Build/$(BUILD_NAME)
CMAKE_BUILD_DIR = CMake/$(CONFIGURATION)

PROJECT_FILES = Makefile CMakeLists.txt Copper-Engine/CMakeLists.txt Copper-Editor/CMakeLists.txt

ENGINE = $(BUILD_DIR)/Copper-Engine/libCopper-Engine.a
EDITOR = $(BUILD_DIR)/Copper-Editor/Copper-Editor

.PHONY: projects engine editor
.PHONY: run
.PHONY: clean

# Build targets

projects: CMake

engine: CMake
	@${MAKE} --no-print-directory -C $(CMAKE_BUILD_DIR)/Copper-Engine -f Makefile

editor: CMake
	@${MAKE} --no-print-directory -C $(CMAKE_BUILD_DIR)/Copper-Editor -f Makefile

# Run targets

run:
	@./$(EDITOR)

# Util

clean:
	@${MAKE} --no-print-directory -C $(CMAKE_BUILD_DIR) -f Makefile clean
	@rm -rf Build
	@rm -rf CMake
	@rm -f compile_commands.json

## Low level targets

CMake: $(PROJECT_FILES)
	@cmake . -B $(CMAKE_BUILD_DIR) -DCMAKE_BUILD_TYPE=$(CONFIGURATION) -DCMAKE_EXPORT_COMPILE_COMMANDS=1
	@rm -f compile_commands.json
	@ln -s $(CMAKE_BUILD_DIR)/compile_commands.json compile_commands.json
