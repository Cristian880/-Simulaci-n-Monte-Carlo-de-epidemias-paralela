CC = gcc
CFLAGS = -fopenmp -O2 -Wall -Wextra -lm
TARGET = main
SRC_DIR = src
SOURCES = $(SRC_DIR)/main.c $(SRC_DIR)/simulacion_omp.c $(SRC_DIR)/utilidades.c
OBJECTS = $(SOURCES:.c=.o)

all: $(TARGET)

$(TARGET): $(SOURCES)
	$(CC) $(CFLAGS) -o $@ $^

clean:
	rm -f $(TARGET) $(OBJECTS)

run: $(TARGET)
	./$(TARGET)

.PHONY: all clean run