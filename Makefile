CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -pedantic -O2
TARGET = perceptron
SRC = src/main.c src/perceptron.c

.PHONY: all build run clean

all: build

build: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

run: build
	./$(TARGET)

clean:
	cmd /C "del /Q /F $(TARGET) 2>nul & del /Q /F $(TARGET).exe 2>nul & exit /b 0"
