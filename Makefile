CC = gcc
CFLAGS = -Wall -Wextra -g

# List of source files
SRCS = main.c cpu.c instructions.c memory.c decode.c

# Name of the final executable
TARGET = 6502_emu

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CC) $(CFLAGS) $(SRCS) -o $(TARGET)

clean:
	rm -f $(TARGET)
