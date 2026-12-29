# Plain-make build. Mirrors CMakeLists.txt; keep both in sync.
# Sources under src/ are found automatically; header dependencies are tracked via -MMD.

TARGET    := sphere
BUILD     ?= debug
SRC_DIR   := src
ASSET_DIR := assets
OUT_DIR   := build/make/$(BUILD)
OBJ_DIR   := $(OUT_DIR)/obj
BIN       := $(OUT_DIR)/$(TARGET)

CXX      ?= g++
CXXFLAGS := -std=c++23 -Wall -Wextra -Wpedantic -MMD -MP
CXXFLAGS += $(shell pkg-config --cflags raylib 2>/dev/null)
LDLIBS   := $(shell pkg-config --libs raylib 2>/dev/null || echo -lraylib)
LDLIBS   += -lGL -lm -lpthread -ldl -lrt -lX11

ifeq ($(BUILD),release)
    CXXFLAGS += -O2 -DNDEBUG
else
    CXXFLAGS += -g -O0
endif

SRCS := $(shell find $(SRC_DIR) -name '*.cpp')
OBJS := $(SRCS:$(SRC_DIR)/%.cpp=$(OBJ_DIR)/%.o)
DEPS := $(OBJS:.o=.d)

.PHONY: all run release clean assets

all: $(BIN) assets

$(BIN): $(OBJS)
	@mkdir -p $(@D)
	$(CXX) $(OBJS) -o $@ $(LDFLAGS) $(LDLIBS)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp
	@mkdir -p $(@D)
	$(CXX) $(CXXFLAGS) -c $< -o $@

assets:
	@if [ -d $(ASSET_DIR) ]; then \
		mkdir -p $(OUT_DIR)/$(ASSET_DIR) && \
		cp -r $(ASSET_DIR)/. $(OUT_DIR)/$(ASSET_DIR)/; \
	fi

run: all
	cd $(OUT_DIR) && ./$(TARGET)

release:
	$(MAKE) BUILD=release

clean:
	rm -rf build/make

-include $(DEPS)
