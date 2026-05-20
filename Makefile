CC      = gcc
CFLAGS  = -Wall -Wextra -pedantic -std=c11
TARGET  = tarea
SRC     = tarea.c

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRC)

clean:
	rm -f $(TARGET)
