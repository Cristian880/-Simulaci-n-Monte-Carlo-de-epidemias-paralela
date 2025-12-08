CC = gcc
CFLAGS = -O3 -Wall -std=c11 -fopenmp
LDFLAGS = -lm -fopenmp

TARGET = bin/validar
SOURCE = validar.c

all: $(TARGET)

$(TARGET): $(SOURCE)
	mkdir -p bin
	$(CC) $(CFLAGS) -o $(TARGET) $(SOURCE) $(LDFLAGS)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all run clean
