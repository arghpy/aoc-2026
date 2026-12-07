CFLAGS := -Wall -Wextra -Wpedantic -Werror

SRC        := ./src
BUILD      := ./build
THIRDPARTY := ./thirdparty

UTILS := $(THIRDPARTY)/utils/c

INCLUDES := -I$(UTILS)
LIBS     :=

# Selected day (default: day1)
DAY ?= day1

DAY_SRC   := $(SRC)/$(DAY)
DAY_BUILD := $(BUILD)/$(DAY)

SRCS := $(wildcard $(DAY_SRC)/*.c)
OBJS := $(SRCS:$(DAY_SRC)/%.c=$(DAY_BUILD)/%.o)

TARGET := $(DAY_BUILD)/main

.PHONY: all debug perf run bear clean $(patsubst src/%,%,$(wildcard src/day*))

# Build selected day
all: $(TARGET)

# Allow: make day1, make day2, ...
$(patsubst src/%,%,$(wildcard src/day*)):
	$(MAKE) DAY=$@ all

$(TARGET): $(OBJS)
	$(CC) $^ -o $@ $(LIBS)

$(DAY_BUILD)/%.o: $(DAY_SRC)/%.c
	mkdir -p $(DAY_BUILD)
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

debug: CFLAGS += -ggdb
debug: clean $(TARGET)
	gf2 $(TARGET)

perf: CFLAGS += -O3 -march=native
perf: clean $(TARGET)

run: $(TARGET)
	./$(TARGET)

bear:
	@echo "Creating compile_commands.json..."
	bear -- $(MAKE) -B DAY=$(DAY) all

clean:
	@echo "Cleaning..."
	rm -rf $(BUILD)
