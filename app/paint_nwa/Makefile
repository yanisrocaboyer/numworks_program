Q ?= @
CC = arm-none-eabi-gcc
CXX = arm-none-eabi-g++
BUILD_DIR = target
NWLINK = npx --yes -- nwlink@1.0.0

CPPFLAGS = -std=c++11 -fno-exceptions -Os -Wall -Wextra
CPPFLAGS += $(shell $(NWLINK) eadk-cflags-device)
CPPFLAGS += -fdata-sections -ffunction-sections

LDFLAGS = $(shell $(NWLINK) eadk-ldflags-device)
LDFLAGS += --specs=nano.specs
LDFLAGS += -Wl,-e,main -Wl,-u,eadk_app_name -Wl,-u,eadk_app_icon -Wl,-u,eadk_api_level
LDFLAGS += -Wl,--gc-sections

.PHONY: all build clean
all: build

build: $(BUILD_DIR)/paint.nwa

$(BUILD_DIR)/paint.nwa: $(BUILD_DIR)/main.o $(BUILD_DIR)/icon.o
	$(Q)$(CC) $(CPPFLAGS) $(LDFLAGS) $^ -o $@

$(BUILD_DIR)/main.o: src/main.cpp src/eadkpp.h | $(BUILD_DIR)
	$(Q)$(CXX) $(CPPFLAGS) -c $< -o $@

$(BUILD_DIR)/icon.o: src/icon.png | $(BUILD_DIR)
	$(Q)$(NWLINK) png-icon-o $< $@

$(BUILD_DIR):
	$(Q)mkdir -p $@

clean:
	rm -rf $(BUILD_DIR)
