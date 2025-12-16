.PHONY: all s21_grep clang-format 

CC = gcc
CFLAGS = -Wall -Werror -Wextra -std=c11
BUILD_DIR = ./

GREP_SOURCES = main.c option_func.c output.c parsing_func.c struct_func.c
GREP_OBJECTS = $(GREP_SOURCES:.c=.o)


s21_grep: $(GREP_OBJECTS)
	$(CC) $(CFLAGS) $(GREP_OBJECTS) -o $(BUILD_DIR)/s21_grep

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clang-format:
	cp ../../materials/linters/.clang-format ./
	clang-format -i *.c *.h
	rm .clang-format

check:
	cppcheck --enable=all --suppress=missingIncludeSystem \
		--checkers-report=checkers.txt *.c

push: clang-format check clean
	git add .
	git commit -m "develop clang"
	git push

leak:
	valgrind --leak-check=full --track-origins=yes ./s21_grep

clean:
	rm -f *.o
	rm -f s21_grep
	rm -f *.txt