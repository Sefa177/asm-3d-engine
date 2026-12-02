ASM      := nasm
CC       := gcc
ASMFLAGS := -f elf64
CFLAGS   := -std=c11 -O3 -Wall -Wextra -Iinclude
LDFLAGS  := -lX11 -lm

BUILD    := build
TARGET   := $(BUILD)/asm-3d-engine

all: $(TARGET)

$(BUILD)/raster.o: asm/raster.asm
	@mkdir -p $(BUILD)
	$(ASM) $(ASMFLAGS) $< -o $@

$(BUILD)/math3d.o: src/math3d.c
	@mkdir -p $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/main.o: src/main.c
	@mkdir -p $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(TARGET): $(BUILD)/raster.o $(BUILD)/math3d.o $(BUILD)/main.o
	$(CC) $^ -o $@ $(LDFLAGS)

run: all
	./$(TARGET)

clean:
	rm -rf $(BUILD)
