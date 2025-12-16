.PHONY: all s21_cat clang-format 

CC = gcc
CFLAGS = -Wall -Werror -Wextra -std=c11
BUILD_DIR = ./

CAT_SOURCES = main.c files_operations.c flags_functions.c struct_operations.c
CAT_OBJECTS = $(CAT_SOURCES:.c=.o)


s21_cat: $(CAT_OBJECTS)
	$(CC) $(CFLAGS) $(CAT_OBJECTS) -o $(BUILD_DIR)/s21_cat

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clang-format:
	cp ../../materials/linters/.clang-format ./
	clang-format -i *.c *.h
	rm .clang-format

check:
	cppcheck --enable=all --suppress=missingIncludeSystem \
		--checkers-report=checkers.txt *.c

push: clean clang-format check
	git add .
	git commit -m "develop clang"
	git push

leak:
	valgrind --leak-check=full --track-origins=yes ./s21_cat

clean:
	rm -f *.o
	rm -f *.txt
	rm -f s21_cat