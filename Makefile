CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -g
TARGET = echo_server
SRC = echo_server.c

all: run

build:
	$(CC) $(SRC) -o $(TARGET) $(CFLAGS)
run: build
	./$(TARGET)

clean:
	rm -f $(TARGET)
