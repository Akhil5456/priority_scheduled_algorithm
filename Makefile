CC = gcc
CFLAGS = -std=c11 -O2 -Wall -Wextra -Wpedantic
SOURCES = main.c input.c existing.c proposed.c scheduler.c metrics.c dashboard.c
HEADERS = process.h input.h existing.h proposed.h scheduler.h metrics.h dashboard.h
TARGET = scheduler

.PHONY: all run test clean
all: $(TARGET)

$(TARGET): $(SOURCES) $(HEADERS)
	$(CC) $(CFLAGS) $(SOURCES) -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

test: $(TARGET)
	python3 tests/test_scheduler.py

clean:
	rm -f $(TARGET) scheduler.exe *.o
