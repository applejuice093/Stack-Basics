CC     ?= gcc
CFLAGS ?= -std=c99 -Wall -Wextra -pedantic -O2
BUILD  := build

all: $(BUILD)/stack_demo

$(BUILD)/stack_demo: src/stack.c src/main.c src/stack.h | $(BUILD)
	$(CC) $(CFLAGS) src/stack.c src/main.c -o $@

$(BUILD)/test_stack: src/stack.c tests/test_stack.c src/stack.h | $(BUILD)
	$(CC) $(CFLAGS) -UNDEBUG src/stack.c tests/test_stack.c -o $@

example: $(BUILD)/balanced_brackets $(BUILD)/postfix_eval $(BUILD)/infix_to_postfix

$(BUILD)/balanced_brackets: src/stack.c examples/balanced_brackets.c src/stack.h examples/balanced_brackets.h examples/cli_input.h | $(BUILD)
	$(CC) $(CFLAGS) src/stack.c examples/balanced_brackets.c -o $@

$(BUILD)/postfix_eval: src/stack.c examples/postfix_eval.c src/stack.h examples/postfix_eval.h examples/cli_input.h | $(BUILD)
	$(CC) $(CFLAGS) src/stack.c examples/postfix_eval.c -o $@

$(BUILD)/infix_to_postfix: src/stack.c examples/infix_to_postfix.c src/stack.h examples/infix_to_postfix.h examples/cli_input.h | $(BUILD)
	$(CC) $(CFLAGS) src/stack.c examples/infix_to_postfix.c -o $@

$(BUILD)/test_brackets: src/stack.c examples/balanced_brackets.c tests/test_brackets.c src/stack.h examples/balanced_brackets.h | $(BUILD)
	$(CC) $(CFLAGS) -UNDEBUG -DNO_MAIN src/stack.c examples/balanced_brackets.c tests/test_brackets.c -o $@

$(BUILD)/test_postfix: src/stack.c examples/postfix_eval.c tests/test_postfix.c src/stack.h examples/postfix_eval.h | $(BUILD)
	$(CC) $(CFLAGS) -UNDEBUG -DNO_MAIN src/stack.c examples/postfix_eval.c tests/test_postfix.c -o $@

INFIX_SRCS := src/stack.c examples/infix_to_postfix.c examples/postfix_eval.c tests/test_infix.c

$(BUILD)/test_infix: $(INFIX_SRCS) src/stack.h examples/infix_to_postfix.h examples/postfix_eval.h | $(BUILD)
	$(CC) $(CFLAGS) -UNDEBUG -DNO_MAIN $(INFIX_SRCS) -o $@

test: $(BUILD)/test_stack $(BUILD)/test_brackets $(BUILD)/test_postfix $(BUILD)/test_infix $(BUILD)/stack_demo $(BUILD)/balanced_brackets $(BUILD)/postfix_eval $(BUILD)/infix_to_postfix
	./$(BUILD)/test_stack
	./$(BUILD)/test_brackets
	./$(BUILD)/test_postfix
	./$(BUILD)/test_infix
	sh tests/demo_test.sh ./$(BUILD)/stack_demo
	sh tests/brackets_cli_test.sh ./$(BUILD)/balanced_brackets
	sh tests/postfix_cli_test.sh ./$(BUILD)/postfix_eval
	sh tests/infix_cli_test.sh ./$(BUILD)/infix_to_postfix ./$(BUILD)/postfix_eval
	sh tests/stdin_cli_test.sh ./$(BUILD)/balanced_brackets ./$(BUILD)/postfix_eval ./$(BUILD)/infix_to_postfix

# Run the unit tests under AddressSanitizer and UBSan (GCC or Clang) to
# catch out-of-bounds array access and other undefined behaviour.
SANFLAGS := -std=c99 -Wall -Wextra -g -O1 -fsanitize=address,undefined -fno-omit-frame-pointer

sanitize: | $(BUILD)
	$(CC) $(SANFLAGS) -UNDEBUG src/stack.c tests/test_stack.c -o $(BUILD)/test_stack_san
	$(CC) $(SANFLAGS) -UNDEBUG -DNO_MAIN src/stack.c examples/balanced_brackets.c tests/test_brackets.c -o $(BUILD)/test_brackets_san
	$(CC) $(SANFLAGS) -UNDEBUG -DNO_MAIN src/stack.c examples/postfix_eval.c tests/test_postfix.c -o $(BUILD)/test_postfix_san
	./$(BUILD)/test_stack_san
	./$(BUILD)/test_brackets_san
	$(CC) $(SANFLAGS) -UNDEBUG -DNO_MAIN $(INFIX_SRCS) -o $(BUILD)/test_infix_san
	./$(BUILD)/test_postfix_san
	./$(BUILD)/test_infix_san

$(BUILD):
	mkdir -p $(BUILD)

clean:
	rm -rf $(BUILD)

.PHONY: all test clean example sanitize
