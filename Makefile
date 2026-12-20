COMPILER = clang

BUILD ?= release
BUILD_DIR = build/$(BUILD)

COMMON_FLAGS = -std=c99 -Weverything -Wno-declaration-after-statement -Wno-bad-function-cast -Wno-newline-eof -Wno-unsafe-buffer-usage -Wno-unused

SOURCES = $(wildcard src/*.c)
OBJECTS = $(SOURCES:src/%.c=$(BUILD_DIR)/%.o)
FRAGMENTS = $(OBJECTS:.o=.o.json)

TARGET = $(BUILD_DIR)/main

DEPFLAGS = -MMD -MP
DEPS = $(OBJECTS:.o=.d)

-include $(DEPS)

SAN_FLAGS =
LTO_FLAGS =

ifeq ($(BUILD),debug)
	OPT_FLAGS = -O0 -g3 -fno-omit-frame-pointer
	SAN_FLAGS = -fsanitize=address,undefined -fno-sanitize-leak -fno-sanitize-recover=all

else ifeq ($(BUILD),release)
	OPT_FLAGS = -O3 -DNDEBUG -fno-math-errno -ffp-contract=fast
	LTO_FLAGS = -flto=thin

else ifeq ($(BUILD),relwithdebinfo)
	OPT_FLAGS = -O2 -g

else ifeq ($(BUILD),valgrind)
	OPT_FLAGS = -O2 -g3 -fno-omit-frame-pointer

else
	$(error Unknown build config: $(BUILD))
endif

CFLAGS  = $(COMMON_FLAGS) $(OPT_FLAGS) $(SAN_FLAGS) $(LTO_FLAGS)
LDFLAGS = $(LTO_FLAGS) $(SAN_FLAGS)
LDLIBS  = -lm

.PHONY: all clean run compdb

all: $(TARGET) compile_commands.json

$(BUILD_DIR)/%.o: src/%.c Makefile
	@mkdir -p $(@D)
	@$(COMPILER) $(CFLAGS) $(DEPFLAGS) -MJ $@.json -c $< -o $@

$(TARGET): $(OBJECTS)
	@$(COMPILER) $(LDFLAGS) $^ $(LDLIBS) -o $@

compile_commands.json: $(OBJECTS)
	@sed -e '1s/^/[\n/' -e '$$s/,$$/\n]/' $(FRAGMENTS) > $@

compdb: compile_commands.json

run: $(TARGET)
	@./$(TARGET)

clean:
	@rm -rf build compile_commands.json
