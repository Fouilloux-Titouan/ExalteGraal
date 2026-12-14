CC ?= gcc
RANDOM_FUN ?= GAUSSIAN
TRANSFORM_FUN ?= LINEAR
DEFINE_RANDOM_FUN = -D$(RANDOM_FUN)_RANDOM_FUN
DEFINE_TRANSFORM_FUN = -D$(TRANSFORM_FUN)_TRANSFORM_FUN
EXALTEGRAAL_FLAGS = $(DEFINE_RANDOM_FUN) $(DEFINE_TRANSFORM_FUN)
CFLAGS = -Wall -Wextra -g3 $(EXALTEGRAAL_FLAGS) -I src
LDFLAGS = -lm

SRC_DIR = src
TEST_DIR = test
SRCS = $(wildcard $(SRC_DIR)/*.c)
OBJS = $(SRCS:.c=.o)
OBJS_NO_MAIN = $(filter-out $(SRC_DIR)/main.o, $(OBJS))

TEST_SRCS = $(wildcard $(TEST_DIR)/*.c)
TEST_OBJS = $(TEST_SRCS:.c=.o)
TEST_BINS = $(TEST_SRCS:.c=)

TARGET = project

all: compile

compile: compile_code compile_tests
	@echo "Done compiling everything (code + tests)"

compile_code: $(TARGET)
	@echo "Code compiled successfully"

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

compile_tests: $(TEST_BINS)
	@echo "Tests compiled successfully"

$(TEST_DIR)/%: $(TEST_DIR)/%.o $(OBJS_NO_MAIN)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

test: compile_tests
	@echo "Run the tests"
	@for t in $(TEST_BINS); do \
		echo "--- Exécution de $$t ---"; \
		./$$t || exit 1; \
	done
	
clean:
	rm -f $(OBJS) $(TEST_OBJS) $(TARGET) $(TEST_BINS)
	rm -f $(shell find . -name '*~')

helper:
	rm -f helper
	cc src/quest.c src/helper.c src/stat.c -o helper

.PHONY: all clean compile compile_code compile_tests test