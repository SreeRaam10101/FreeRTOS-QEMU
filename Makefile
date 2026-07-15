CROSS   = /Users/raam/opt/arm-gnu-toolchain-15.2.rel1-darwin-arm64-arm-none-eabi/bin/arm-none-eabi-
CC      = $(CROSS)gcc
SIZE    = $(CROSS)size
CFLAGS  = -mcpu=cortex-m3 -mthumb -nostdlib -nostartfiles -ffreestanding -Wall -Wextra -O0 -g
LDFLAGS = -mcpu=cortex-m3 -mthumb -T board/linker.ld -nostdlib -nostartfiles
LDLIBS  = -Wl,--start-group -lc -lgcc -Wl,--end-group

KERNEL_DIR         = FreeRTOS-Kernel
KERNEL_PORT_DIR    = $(KERNEL_DIR)/portable/GCC/ARM_CM3
KERNEL_MEMMANG_DIR = $(KERNEL_DIR)/portable/MemMang

INCLUDE_DIRS = -Iapp -Iboard -I$(KERNEL_DIR)/include -I$(KERNEL_PORT_DIR)
CFLAGS += $(INCLUDE_DIRS)

SOURCE_FILES = \
	board/startup.c \
	app/main.c \
	app/uart.c \
	app/periodic_task.c \
	app/queue_demo.c \
	$(KERNEL_DIR)/tasks.c \
	$(KERNEL_DIR)/list.c \
	$(KERNEL_DIR)/queue.c \
	$(KERNEL_MEMMANG_DIR)/heap_4.c \
	$(KERNEL_PORT_DIR)/port.c

OBJS = $(SOURCE_FILES:.c=.o)

all: build/firmware.elf

build:
	mkdir -p build

build/firmware.elf: $(OBJS) board/linker.ld | build
	$(CC) $(LDFLAGS) -o $@ $(OBJS) $(LDLIBS)
	$(SIZE) $@

%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

clean:
	rm -rf build
	find . -name '*.o' -delete
	find . -name '*.d' -delete

.PHONY: all clean
