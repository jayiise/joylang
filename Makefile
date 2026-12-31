.DEFAULT_GOAL := all

CC = gcc
TARGET_ROOT ?= $(CURDIR)/build
BIN_DIR := $(TARGET_ROOT)/usr/bin
DATA_DIR := $(TARGET_ROOT)/usr/share/joylang

SOURCES := $(wildcard src/*.c)
HEADERS := $(wildcard src/*.h)

.PHONY: all stage-data clean

all: $(BIN_DIR)/joylang stage-data

$(BIN_DIR)/joylang: $(SOURCES) $(HEADERS) | $(BIN_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(SOURCES) $(LDFLAGS) $(LDLIBS) -o "$@"

$(BIN_DIR):
	mkdir -p "$@"

stage-data:
	mkdir -p "$(DATA_DIR)"
	rm -rf "$(DATA_DIR)"/*
	cp -rf data/* "$(DATA_DIR)/"

clean:
	rm -f "$(BIN_DIR)/joylang"
	rm -rf "$(DATA_DIR)"
