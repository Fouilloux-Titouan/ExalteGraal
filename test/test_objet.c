#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "objet.h"
#include "stat.h"

static int created_count = 0;

static struct objet* gen_counted(enum objet_type type, int level) {
    struct objet* o = objet_generate(type, level);
    if (objet_is_valid(o)) {
        created_count++;
    }
    return o;
}

void test_invalid_objet(void) {
    struct objet* inv = objet_generate_invalid();

    assert(objet_is_valid(NULL) == 0);
    assert(objet_is_valid(inv) == 0);
    assert(strcmp(objet_name(NULL), "/!\\ INVALID_OBJET /!\\") == 0);
    assert(strcmp(objet_name(inv), "/!\\ INVALID_OBJET /!\\") == 0);
    assert(objet_stat(NULL, STR) == 0);
    assert(objet_stat(inv, STR) == 0);
    assert(objet_stat(inv, STAT_COUNT) == 0);
    assert(objet_turn_reduction(NULL) == 0);
    assert(objet_turn_reduction(inv) == 0);
    assert(objet_lvl(NULL) == 0);
    assert(objet_lvl(inv) == 0);
}

void test_objet_generation_basic(void) {
    enum objet_type types[OBJET_TYPE_COUNT] = {ARME, POTION, MONTURE};

    for (int t = 0; t < OBJET_TYPE_COUNT; t++) {
        struct objet* o0 = gen_counted(types[t], 0);
        assert(objet_is_valid(o0) == 1);
        assert(objet_name(o0) != NULL && strlen(objet_name(o0)) > 0);
        assert(strcmp(objet_name(o0), "/!\\ INVALID_OBJET /!\\") != 0);
        assert(objet_lvl(o0) == 0);
        assert(objet_turn_reduction(o0) == 0);
        assert(objet_stat(o0, STAT_COUNT) == 0);
        for (int s = 0; s < STAT_COUNT; s++) {
            assert(objet_stat(o0, (enum stat_t)s) == 0);
        }
    }

    struct objet* o_neg = gen_counted(ARME, -3);
    assert(objet_is_valid(o_neg) == 1);
    assert(objet_lvl(o_neg) == 0);

    for (int t = 0; t < OBJET_TYPE_COUNT; t++) {
        struct objet* o = gen_counted(types[t], 10);
        assert(objet_is_valid(o) == 1);
        assert(objet_lvl(o) == 10);

        unsigned int sum = objet_turn_reduction(o);
        if (types[t] == MONTURE) {
            assert(sum <= 3);
        } else {
            assert(sum == 0);
        }
        for (int s = 0; s < STAT_COUNT; s++) {
            unsigned int val = objet_stat(o, (enum stat_t)s);
            assert(val <= STAT_MAX_VALUE);
            sum += val;
        }
        assert(sum == 10);
    }
}

void test_objet_max_level(void) {
    int max_stats = STAT_COUNT * STAT_MAX_VALUE;

    struct objet* arme = gen_counted(ARME, max_stats + 10);
    assert(objet_is_valid(arme) == 1);
    assert(objet_lvl(arme) == (unsigned int)max_stats);
    assert(objet_turn_reduction(arme) == 0);
    for (int s = 0; s < STAT_COUNT; s++) {
        assert(objet_stat(arme, (enum stat_t)s) == STAT_MAX_VALUE);
    }

    struct objet* monture = gen_counted(MONTURE, max_stats + 10);
    assert(objet_is_valid(monture) == 1);
    assert(objet_lvl(monture) == (unsigned int)(max_stats + 3));
    assert(objet_turn_reduction(monture) == 3);
    for (int s = 0; s < STAT_COUNT; s++) {
        assert(objet_stat(monture, (enum stat_t)s) == STAT_MAX_VALUE);
    }
}

void test_objet_pool_exhaustion(void) {
    while (created_count < 64) {
        struct objet* o = gen_counted(ARME, 1);
        assert(objet_is_valid(o) == 1);
    }
    assert(objet_is_valid(objet_generate(ARME, 1)) == 0);
}

int main(void) {
    srand(42);
    test_invalid_objet();
    test_objet_generation_basic();
    test_objet_max_level();
    test_objet_pool_exhaustion();

    printf("Tous les tests objet.c sont passés avec succès !\n");
    return 0;
}