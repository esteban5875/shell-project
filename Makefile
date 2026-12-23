CC      := gcc
CFLAGS  := -Wall -Wextra -std=c11 -g -Isrc/include
OUT     := out
TARGET  := $(OUT)/main

SRCS := $(shell find src -name '*.c')
OBJS := $(SRCS:src/%.c=$(OUT)/%.o)
DEPS := $(OBJS:.o=.d)

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $@ -lreadline
$(OUT)/%.o: src/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -MMD -MP -c $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -rf $(OUT)

-include $(DEPS)
