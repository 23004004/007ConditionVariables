CC = gcc
TARGET = a

all:
	$(CC) -o $(TARGET) main.c condition.c -pthread

clean:
	rm -f $(TARGET)