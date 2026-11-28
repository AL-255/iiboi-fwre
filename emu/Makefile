CC      ?= gcc
CFLAGS  := -std=c11 -O2 -Wall -Wextra -Iinclude
LDFLAGS := -lm

# Auto-detect SDL2 unless USE_SDL2=0 is explicitly passed
USE_SDL2 ?= $(shell pkg-config --exists sdl2 && echo 1 || echo 0)
ifeq ($(USE_SDL2),1)
    CFLAGS  += -DHAVE_SDL2 $(shell pkg-config --cflags sdl2)
    LDFLAGS += $(shell pkg-config --libs sdl2)
endif

CORE_SRCS := \
    src/cpu_x86.c \
    src/i186_pcb.c \
    src/cpu_6809.c \
    src/ipc_bus.c \
    src/board_exp.c \
    src/board_dsy.c \
    src/board_tbc.c \
    src/board_acqm.c \
    src/video_out.c \
    src/front_panel.c \
    src/machine.c

CORE_OBJS := $(CORE_SRCS:.c=.o)
MAIN_OBJ  := src/main.o
TEST_OBJ  := tests/test_boot.o

TARGET    := tek11801_emu
TEST_BIN  := test_boot

.PHONY: all clean test

all: $(TARGET) $(TEST_BIN)

$(TARGET): $(CORE_OBJS) $(MAIN_OBJ)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

$(TEST_BIN): $(CORE_OBJS) $(TEST_OBJ)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

%.o: %.c include/*.h
	$(CC) $(CFLAGS) -c -o $@ $<

test: $(TEST_BIN)
	./$(TEST_BIN) ../firmware

clean:
	rm -f $(CORE_OBJS) $(MAIN_OBJ) $(TEST_OBJ) $(TARGET) $(TEST_BIN)
