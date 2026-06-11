# Makefile for TS4_Lite_UI
# Build the application using MinGW-w64 and the prebuilt GUIX/ThreadX libraries.

PREFIX ?= i686-w64-mingw32
CC := $(PREFIX)-gcc
RM ?= rm -f
MKDIR_P ?= mkdir -p

BUILD_DIR := build
CURRENT_NAME := $(notdir $(CURDIR))
TARGET := $(BUILD_DIR)/$(CURRENT_NAME).exe
SRC_DIRS := . src resources
SRCS := $(sort $(foreach d,$(SRC_DIRS),$(wildcard $(d)/*.c)))
OBJS := $(patsubst %.c,$(BUILD_DIR)/%.o,$(SRCS))
LIBS := lib/guix/libguix.a lib/threadx/libthreadx.a
INCLUDES := -Iinc \
	-Ilib/guix/common/inc \
	-Ilib/guix/ports/win32/inc \
	-Ilib/threadx/common/inc \
	-Ilib/threadx/ports/win32/vs_2019/inc
CFLAGS := -m32 -O2 -std=c11 -Wall -Wextra $(INCLUDES)
LDFLAGS := -m32 -lwinmm -luser32 -lgdi32

.PHONY: all clean
all: $(BUILD_DIR) $(TARGET)

$(BUILD_DIR):
	$(MKDIR_P) $(BUILD_DIR)

$(BUILD_DIR)/%.o: %.c
	$(MKDIR_P) $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

$(TARGET): $(OBJS) $(LIBS)
	$(CC) $(CFLAGS) $(OBJS) $(LIBS) $(LDFLAGS) -o $@

clean:
	$(RM) $(shell find $(BUILD_DIR) -name '*.o' 2>/dev/null) $(TARGET)
