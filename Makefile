TARGET = minikernel
CC = gcc
CFLAGS = -Wall -Wextra -Iinclude -pthread

SRCS = src/main.c src/queue.c src/cpu.c src/metrics.c

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CC) $(CFLAGS) $(SRCS) -o $(TARGET)
clean:
	rm -f $(TARGET)	
# compilar especificamente la prueba de la cola
test: src/queue.c tests/test_queue.c
	$(CC) $(CFLAGS) src/queue.c tests/test_queue.c -o tests/run_tests

# Limpiar tambien el ejecutable de pruebas
clean_test:
	rm -f tests/run_tests


