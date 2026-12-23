CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c11 -Isrc

TARGET = tictactoe
TEST_TARGET = test_runner

SRCS = src/main.c src/game.c
TEST_SRCS = tests/unit_tests.c src/game.c

.PHONY: all test clean

all: $(TARGET)

$(TARGET): $(SRCS) src/tic_tac_toe.h
	$(CC) $(CFLAGS) $(SRCS) -o $(TARGET)

$(TEST_TARGET): $(TEST_SRCS) src/tic_tac_toe.h
	$(CC) $(CFLAGS) $(TEST_SRCS) -o $(TEST_TARGET)

test: $(TARGET) $(TEST_TARGET)
	./$(TEST_TARGET)
	bash tests/run_tests.sh

clean:
	rm -f $(TARGET) $(TEST_TARGET)
