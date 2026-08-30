# rmdir-toto — GNU Make build
# Release: -Wall -Wextra -Wpedantic -Werror (zero warnings).

CC := $(shell command -v gcc >/dev/null 2>&1 && echo gcc || echo clang)

CFLAGS := -std=c11 -Wall -Wextra -Wpedantic -Werror \
	-D_POSIX_C_SOURCE=200809L -Iinclude -O2

CFLAGS_DEBUG := -std=c11 -Wall -Wextra -Wpedantic -Werror \
	-D_POSIX_C_SOURCE=200809L -Iinclude \
	-g -O1 -fsanitize=address,undefined -fno-omit-frame-pointer

BUILD_DIR := build
TEST_BUILD_DIR := build/tests

SRCS := src/main.c src/rmdir_toto_emit.c src/rmdir_toto_remove.c \
	src/rmdir_toto_cli.c

OBJS := $(BUILD_DIR)/main.o $(BUILD_DIR)/rmdir_toto_emit.o \
	$(BUILD_DIR)/rmdir_toto_remove.o $(BUILD_DIR)/rmdir_toto_cli.o

BIN := $(BUILD_DIR)/rmdir-toto
BIN_DEBUG := $(BUILD_DIR)/rmdir-toto-debug

TEST_SRCS := tests/test_runner.c \
	tests/test_strip_two_level.c \
	tests/test_strip_multi_level.c \
	tests/test_strip_trailing_slash.c \
	tests/test_strip_no_parent.c \
	tests/test_strip_root.c

TEST_OBJS := $(TEST_BUILD_DIR)/test_runner.o \
	$(TEST_BUILD_DIR)/test_strip_two_level.o \
	$(TEST_BUILD_DIR)/test_strip_multi_level.o \
	$(TEST_BUILD_DIR)/test_strip_trailing_slash.o \
	$(TEST_BUILD_DIR)/test_strip_no_parent.o \
	$(TEST_BUILD_DIR)/test_strip_root.o
	
TEST_CORE := $(TEST_BUILD_DIR)/test_core

.PHONY: all debug test clean install

all: $(BIN)

$(BIN): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS)

$(BUILD_DIR)/main.o: src/main.c
	$(CC) $(CFLAGS) -c -o $@ $<

$(BUILD_DIR)/rmdir_toto_emit.o: src/rmdir_toto_emit.c
	$(CC) $(CFLAGS) -c -o $@ $<

$(BUILD_DIR)/rmdir_toto_remove.o: src/rmdir_toto_remove.c
	$(CC) $(CFLAGS) -c -o $@ $<

$(BUILD_DIR)/rmdir_toto_cli.o: src/rmdir_toto_cli.c
	$(CC) $(CFLAGS) -c -o $@ $<

# Debug binary: one-step link from sources (do not reuse release .o).
debug: $(BIN_DEBUG)

$(BIN_DEBUG): $(SRCS)
	$(CC) $(CFLAGS_DEBUG) -o $@ $(SRCS)

$(TEST_BUILD_DIR)/%.o: tests/%.c
	$(CC) $(CFLAGS) -c -o $@ $<

$(TEST_CORE): $(TEST_OBJS)
	$(CC) $(CFLAGS) -o $@ $(TEST_OBJS)

test: $(TEST_CORE)
	./$(TEST_CORE)

clean:
	rm -f $(BUILD_DIR)/*.o $(BIN) $(BIN_DEBUG) $(BIN).exe $(BIN_DEBUG).exe
	rm -f $(TEST_BUILD_DIR)/*.o $(TEST_CORE) $(TEST_CORE).exe

install: $(BIN)
	install -m 755 $(BIN) /usr/local/bin/rmdir-toto
