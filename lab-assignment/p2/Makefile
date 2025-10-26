CC = gcc
CFLAGS = -Wall -Wextra -std=c99
TARGET = minishell
SOURCE = minishell.c

.PHONY: all clean run

all: $(TARGET)

$(TARGET): $(SOURCE)
	$(CC) $(CFLAGS) -o $(TARGET) $(SOURCE)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)

debug: $(SOURCE)
	$(CC) $(CFLAGS) -g -o $(TARGET) $(SOURCE)
