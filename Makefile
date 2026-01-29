CC = gcc
CFLAGS = -Wall -Wextra -O2 -std=c99
TARGET = pi
OBJS = main.o pi.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

main.o: main.c pi.h
	$(CC) $(CFLAGS) -c main.c

pi.o: pi.c pi.h
	$(CC) $(CFLAGS) -c pi.c

clean:
	rm -f $(OBJS) $(TARGET)
