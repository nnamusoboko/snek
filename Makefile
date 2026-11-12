CC		:= 	gcc
CFLAGS	:= 	-Wall -Wextra -fsanitize=address -g -Iinclude

SRC		:= 	src/constants.c \
    		src/gc.c \
        	src/objects/compute.c \
         	src/objects/create_objects.c \
          	src/runtime/stack.c \
           	src/runtime/vm.c \
            src/frontend/lexer.c \
            src/frontend/parser.c

TESTS	:=	tests/munit.c \
           	tests/test_create_objects.c \
            tests/test_compute.c \
            tests/tesf_gc.c \
            tests/test_lexer.c \
            tests/test_parser.c \
            tests/test_main.c

TEST_BIN	:=	run_tests
MAIN_BIN	:= snek

all:	$(MAIN_BIN)	$(TEST_BIN)

$(MAIN_BIN):	$(SRC) $(SRC) src/main.c
	    $(CC) $(CFLAGS)	$^ -o $@

$(TEST_BIN):	$(SRC) $(TESTS)
	    $(CC) $(CFLAGS) $^ -o $@

test:	$(TEST_BIN)
	./$(TEST_BIN)

clean:
	rm -f $(TEST_BIN) $(MAIN_BIN)

.PHONY:	all test clean
