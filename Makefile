CC = gcc
LDFLAGS = -lm


SOURCES = src/parser.c src/io.c src/test.c
OBJECTS = $(SOURCES:.c=.o)
TARGET = src/test

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)


%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@
	
clean:
	rm -f $(OBJECTS) 

run: $(TARGET)
	cd src && ./test

.PHONY: all clean run
