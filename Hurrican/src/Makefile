# Keep the make entry point in sync with the SDL3 CMake build.
# Example: make TARGET=linux_GL2 CMAKE_ARGS=-DHURRICAN_FETCH_SDL3=ON
TARGET ?= linux_GL2
BUILD_DIR ?= ../cmake-build-$(TARGET)
CMAKE_ARGS ?=
CONFIG ?= Release
OUTPUT := ../hurrican
ifneq ($(filter linux_GL1 linux_GL2 linux_GL3,$(TARGET)),)
    OPTIONS := -DRENDERER=$(patsubst linux_%,%,$(TARGET))
    OUTPUT := ../hurricanlinux
else ifneq ($(filter rpi gcw rdu rdu2 pandora,$(TARGET)),)
    OPTIONS := -DPLATFORM=$(shell echo $(TARGET) | tr '[:lower:]' '[:upper:]')
else ifneq ($(TARGET),aros)
    $(error Unknown target $(TARGET))
endif

.PHONY: all clean
all:
	cmake -S .. -B "$(BUILD_DIR)" -DCMAKE_BUILD_TYPE=$(CONFIG) $(OPTIONS) $(CMAKE_ARGS)
	+cmake --build "$(BUILD_DIR)" --config $(CONFIG) --target hurrican
	cmake -E copy_if_different "$(BUILD_DIR)/hurrican" "$(OUTPUT)"

clean:
	if test -f "$(BUILD_DIR)/CMakeCache.txt"; then cmake --build "$(BUILD_DIR)" --target clean; fi
	$(RM) "$(OUTPUT)"
