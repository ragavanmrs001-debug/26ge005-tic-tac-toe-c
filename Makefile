CC = gcc
CFLAGS = -Wall -Wextra -std=c11

TARGET = tictactoe

all: $(TARGET)

$(TARGET): tic_tac_toe.c
	$(CC) $(CFLAGS) tic_tac_toe.c -o $(TARGET)

test: $(TARGET)
	bash tests/run_tests.sh

clean:
	rm -f $(TARGET)
