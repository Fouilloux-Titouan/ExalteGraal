#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "player.h"
#include "quest.h"
#include "stat.h"

void test_invalid_quest(void) {
    initialize_quests(0);
    struct quest_t* inv = generate_invalid_quest();

    assert(quest_is_valid(inv) == 0);
    assert(strcmp(quest_name(inv), "Invalid Quest") == 0);
    assert(quest_slots(inv) == 0);
    assert(quest_duration(inv) == 0);
    assert(quest_level(inv) == 0);
    assert(quest_requirement(inv, STR) == NONE);
    assert(quest_requirement(inv, STAT_COUNT) == NONE);

    quest_complete(inv);
    assert(quest_is_valid(inv) == 0);
}

void test_generate_random_quest_zero_and_bounds(void) {
    initialize_quests(0);
    struct quest_t* q0 = generate_random_quest(QUEST_MAX_DURATION, QUEST_MAX_SLOTS, 0);

    assert(quest_is_valid(q0) == 1);
    assert(quest_name(q0) != NULL && strlen(quest_name(q0)) > 0);
    assert(strcmp(quest_name(q0), "Invalid Quest") != 0);
    assert(quest_duration(q0) >= 1 && quest_duration(q0) <= QUEST_MAX_DURATION);
    assert(quest_slots(q0) >= 1 && quest_slots(q0) <= QUEST_MAX_SLOTS);
    assert(quest_level(q0) == 0);
    assert(quest_requirement(q0, STAT_COUNT) == NONE);
    for (int s = 0; s < STAT_COUNT; s++) {
        assert(quest_requirement(q0, (enum stat_t)s) == ZERO);
    }

    struct quest_t* q_min = generate_random_quest(0, 0, 0);
    assert(quest_is_valid(q_min) == 1);
    assert(quest_duration(q_min) == 1);
    assert(quest_slots(q_min) == 1);
}

void test_generate_random_quest_difficulty(void) {
    unsigned int exact_levels[] = {5, 10, 20};
    for (int i = 0; i < 3; i++) {
        initialize_quests(0);
        struct quest_t* q = generate_random_quest(QUEST_MAX_DURATION, QUEST_MAX_SLOTS, exact_levels[i]);
        assert(quest_is_valid(q) == 1);
        assert(quest_level(q) == exact_levels[i]);
    }

    initialize_quests(42);
    unsigned int above_extreme = STAT_COUNT * requirement_level(EXTREME) + requirement_level(LOW);
    struct quest_t* q_high = generate_random_quest(QUEST_MAX_DURATION, QUEST_MAX_SLOTS, above_extreme);
    assert(quest_is_valid(q_high) == 1);
    assert(quest_level(q_high) == above_extreme);

    initialize_quests(0);
    unsigned int max_lvl = STAT_COUNT * requirement_level(NONE);
    struct quest_t* q_max = generate_random_quest(QUEST_MAX_DURATION, QUEST_MAX_SLOTS, max_lvl + 50);
    assert(quest_is_valid(q_max) == 1);
    assert(quest_level(q_max) == max_lvl);
    for (int s = 0; s < STAT_COUNT; s++) {
        assert(quest_requirement(q_max, (enum stat_t)s) == NONE);
    }
}

void test_quest_complete_and_pool(void) {
    initialize_quests(0);
    struct quest_t* quests[PLAYER_MAX_ENTITIES * NUM_PLAYERS];
    int max_q = PLAYER_MAX_ENTITIES * NUM_PLAYERS;

    for (int i = 0; i < max_q; i++) {
        quests[i] = generate_random_quest(QUEST_MAX_DURATION, QUEST_MAX_SLOTS, 5);
        assert(quest_is_valid(quests[i]) == 1);
    }
    assert(quest_is_valid(generate_random_quest(1, 1, 0)) == 0);

    quest_complete(quests[0]);
    assert(quest_is_valid(quests[0]) == 0);

    struct quest_t* reused = generate_random_quest(1, 1, 0);
    assert(quest_is_valid(reused) == 1);

    initialize_quests(0);
    for (int i = 0; i < max_q; i++) {
        assert(quest_is_valid(quests[i]) == 0);
    }
}

int main(void) {
    srand(42);
    test_invalid_quest();
    test_generate_random_quest_zero_and_bounds();
    test_generate_random_quest_difficulty();
    test_quest_complete_and_pool();

    printf("Tous les tests quest.c sont passés avec succès !\n");
    return 0;
}