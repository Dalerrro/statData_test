CC = gcc
CFLAGS = -Wall -Wextra -O2 -std=c11 -g
LDFLAGS = -lm

OBJ_COMMON = storage.o processing.o
OBJ_MAIN = main_tool.o
OBJ_TEST = test_tool.o

TARGET_MAIN = statdata_tool
TARGET_TEST = test_tool

.PHONY: all clean test

all: $(TARGET_MAIN) $(TARGET_TEST)

$(TARGET_MAIN): $(OBJ_MAIN) $(OBJ_COMMON)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

$(TARGET_TEST): $(OBJ_TEST) $(OBJ_COMMON)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

%.o: %.c statdata.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f *.o $(TARGET_MAIN) $(TARGET_TEST)
	rm -f /tmp/test_*.dat


test: $(TARGET_TEST) $(TARGET_MAIN)
	./$(TARGET_TEST)

