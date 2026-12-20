#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "knights.h"
#include "objet.h"
#include "player.h"
#include "stat.h"

static int created_count = 0;

void test_invalid_knight(void) {
    struct knight* inv = knight_generate_invalid();

    assert(knight_is_valid(NULL) == 0);
    assert(knight_is_valid(inv) == 0);
    assert(strcmp(knight_name(NULL), "/!\\ INVALID_KNIGHT /!\\") == 0);
    assert(strcmp(knight_name(inv), "/!\\ INVALID_KNIGHT /!\\") == 0);
    assert(knight_lvl(NULL) == 0);
    assert(knight_lvl(inv) == 0);
    assert(knight_stat(NULL, STR) == 0);
    assert(knight_stat(inv, STR) == 0);
    assert(knight_stat(inv, STAT_COUNT) == 0);
    assert(knight_stat(inv, (enum stat_t)-1) == 0);

    knight_improve(inv);
    knight_equip_objet(inv, ARME, NULL);
    knight_unequip_all(inv);
    assert(knight_is_valid(inv) == 0);
}

void test_generate_and_improve(void) {
    struct knight* k = knight_generate(0);
    created_count++;

    assert(knight_is_valid(k) == 1);
    assert(knight_name(k) != NULL && strlen(knight_name(k)) > 0);
    assert(strcmp(knight_name(k), "/!\\ INVALID_KNIGHT /!\\") != 0);
    assert(knight_lvl(k) == 0);
    assert(knight_stat(k, STAT_COUNT) == 0);
    assert(knight_stat(k, (enum stat_t)-1) == 0);
    for (int s = 0; s < STAT_COUNT; s++) {
        assert(knight_stat(k, (enum stat_t)s) == 0);
    }

    for (int i = 0; i < 5; i++) {
        knight_improve(k);
    }
    assert(knight_lvl(k) == 5);

    unsigned int max_lvl = (unsigned int)(STAT_COUNT * STAT_MAX_VALUE);
    for (unsigned int i = 5; i < max_lvl; i++) {
        knight_improve(k);
    }
    assert(knight_lvl(k) == max_lvl);
    for (int s = 0; s < STAT_COUNT; s++) {
        assert(knight_stat(k, (enum stat_t)s) == STAT_MAX_VALUE);
    }

    knight_improve(k);
    assert(knight_lvl(k) == max_lvl);
}

void test_generate_level_and_equip(void) {
    struct knight* k = knight_generate(3);
    created_count++;

    assert(knight_is_valid(k) == 1);
    assert(knight_lvl(k) == 3);

    unsigned int base[STAT_COUNT];
    unsigned int sum = 0;
    for (int s = 0; s < STAT_COUNT; s++) {
        base[s] = knight_stat(k, (enum stat_t)s);
        assert(base[s] <= STAT_MAX_VALUE);
        sum += base[s];
    }
    assert(sum == 3);

    struct objet* arme = objet_generate(ARME, 2);
    struct objet* potion = objet_generate(POTION, 2);
    struct objet* monture = objet_generate(MONTURE, 2);

    knight_equip_objet(k, ARME, arme);
    for (int s = 0; s < STAT_COUNT; s++) {
        unsigned int exp = base[s] + objet_stat(arme, (enum stat_t)s);
        if (exp > STAT_MAX_VALUE) {
            exp = STAT_MAX_VALUE;
        }
        assert(knight_stat(k, (enum stat_t)s) == exp);
    }

    knight_equip_objet(k, POTION, potion);
    knight_equip_objet(k, MONTURE, monture);
    unsigned int exp_lvl = 0;
    for (int s = 0; s < STAT_COUNT; s++) {
        unsigned int exp = base[s]
                         + objet_stat(arme, (enum stat_t)s)
                         + objet_stat(potion, (enum stat_t)s)
                         + objet_stat(monture, (enum stat_t)s);
        if (exp > STAT_MAX_VALUE) {
            exp = STAT_MAX_VALUE;
        }
        assert(knight_stat(k, (enum stat_t)s) == exp);
        exp_lvl += exp;
    }
    assert(knight_lvl(k) == exp_lvl);

    struct objet* max_arme = objet_generate(ARME, STAT_COUNT * STAT_MAX_VALUE);
    knight_equip_objet(k, ARME, max_arme);
    for (int s = 0; s < STAT_COUNT; s++) {
        assert(knight_stat(k, (enum stat_t)s) == STAT_MAX_VALUE);
    }
    assert(knight_lvl(k) == (unsigned int)(STAT_COUNT * STAT_MAX_VALUE));

    knight_equip_objet(k, OBJET_TYPE_COUNT, NULL);
    knight_equip_objet(k, (enum objet_type)-1, NULL);
    assert(knight_lvl(k) == (unsigned int)(STAT_COUNT * STAT_MAX_VALUE));

    knight_unequip_all(k);
    for (int s = 0; s < STAT_COUNT; s++) {
        assert(knight_stat(k, (enum stat_t)s) == base[s]);
    }
    assert(knight_lvl(k) == 3);
}

void test_pool_exhaustion(void) {
    int max_knights = PLAYER_MAX_ENTITIES * NUM_PLAYERS;
    while (created_count < max_knights) {
        struct knight* k = knight_generate(1);
        assert(knight_is_valid(k) == 1);
        created_count++;
    }
    assert(knight_is_valid(knight_generate(1)) == 0);
}

int main(void) {
    srand(42);
    int max_knights = PLAYER_MAX_ENTITIES * NUM_PLAYERS;

    test_invalid_knight();
    if (max_knights >= 1) {
        test_generate_and_improve();
    }
    if (max_knights >= 2) {
        test_generate_level_and_equip();
    }
    test_pool_exhaustion();

    printf("Tous les tests knights.c sont passés avec succès !\n");
    return 0;
}