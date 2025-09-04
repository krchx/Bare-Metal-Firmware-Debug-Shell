# Makefile
TARGET = kernel.elf
CC = arm-none-eabi-gcc
AS = arm-none-eabi-as
LD = arm-none-eabi-ld

# Flags
CFLAGS = -ffreestanding -O2 -Wall -Wextra -I include
LDFLAGS = -T linker.ld -nostdlib

# Source Files
S_SRCS = src/startup.s
C_SRCS = src/main.c src/uart.c src/util.c src/commands.c src/shell.c
OBJS = $(S_SRCS:.s=.o) $(C_SRCS:.c=.o)

# Default rule: build the target
all: $(TARGET)

# Rule to link the final executable
$(TARGET): $(OBJS)
	$(LD) $(LDFLAGS) -o $@ $(OBJS)

# Rule to compile C files to object files
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Rule to assemble .s files to object files
%.o: %.s
	$(AS) -o $@ $<

# Rule to run in QEMU
run: all
	qemu-system-arm -M versatilepb -nographic -semihosting -kernel $(TARGET) || true

# Rule to clean up build artifacts
clean:
	rm -f $(TARGET) $(OBJS) src/*.o

.PHONY: all run clean