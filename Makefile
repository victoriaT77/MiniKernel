TARGET = minikernel
CC = gcc
CFLAGS = -Wall -Wextra -Iinclude -pthread

SRCS = src/main.c src/queue.c src/cpu.c src/metrics.c

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CC) $(CFLAGS) $(SRCS) -o $(TARGET)

clean:
	rm -f $(TARGET)