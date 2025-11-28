

CC = clang -std=c11 -Wall
TEST = -DTEST

%_test: %.c
	$(CC) $(TEST) $^ -o $?