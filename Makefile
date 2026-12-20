CC ?= gcc
RANDOM_FUN ?= GAUSSIAN
TRANSFORM_FUN ?= LINEAR
DEFINE_RANDOM_FUN = -D$(RANDOM_FUN)_RANDOM_FUN
DEFINE_TRANSFORM_FUN = -D$(TRANSFORM_FUN)_TRANSFORM_FUN
EXALTEGRAAL_FLAGS = $(DEFINE_RANDOM_FUN) $(DEFINE_TRANSFORM_FUN)
CFLAGS = -Wall -Wextra -g3 $(EXALTEGRAAL_FLAGS) -I src
LDFLAGS = -lm

LIB_SRCS = src/knights.c src/objet.c src/player.c src/quest_panel.c src/quest.c src/score.c src/stat.c
ALL_SRCS = src/main.c $(LIB_SRCS)
OBJS = knights.o main.o objet.o player.o quest_panel.o quest.o score.o stat.o
TEST_BINS = test_knights test_objet test_player test_quest_panel test_quest test_score test_stat

all: compile

compile: compile_code compile_tests
	@echo "Done compiling everything (code + tests)"

compile_code:
	@echo "Compile the code"
	@$(CC) $(CFLAGS) -c $(ALL_SRCS)
	@$(CC) $(OBJS) -o project $(LDFLAGS)

debug: compile_code
	./project -v

compile_tests:
	@echo "Compile the tests"
	@$(CC) $(CFLAGS) test/test_knights.c $(LIB_SRCS) -o test_knights $(LDFLAGS)
	@$(CC) $(CFLAGS) test/test_objet.c $(LIB_SRCS) -o test_objet $(LDFLAGS)
	@$(CC) $(CFLAGS) test/test_player.c $(LIB_SRCS) -o test_player $(LDFLAGS)
	@$(CC) $(CFLAGS) test/test_quest_panel.c $(LIB_SRCS) -o test_quest_panel $(LDFLAGS)
	@$(CC) $(CFLAGS) test/test_quest.c $(LIB_SRCS) -o test_quest $(LDFLAGS)
	@$(CC) $(CFLAGS) test/test_score.c $(LIB_SRCS) -o test_score $(LDFLAGS)
	@$(CC) $(CFLAGS) test/test_stat.c $(LIB_SRCS) -o test_stat $(LDFLAGS)

test: compile_tests
	@echo "Run the tests"
	./test_knights
	./test_objet
	./test_player
	./test_quest_panel
	./test_quest
	./test_score
	./test_stat
	@echo "all tests passed"

helper:
	@echo "Run the machine"
	$(CC) $(CFLAGS) machine/helper.c $(LIB_SRCS) -o helper $(LDFLAGS) && ./helper

clean:
	@rm -f $(shell find . -name '*~' -o -name '*.o')
	@rm -f project helper $(TEST_BINS)
	@rm -rf *.dSYM

.PHONY: all clean compile compile_code compile_tests test debug helper