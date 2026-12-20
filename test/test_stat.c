#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "stat.h"

void test_stat_strings(void) {
    assert(strcmp(stat_full_string(STR), "STRENGTH") == 0);
    assert(strcmp(stat_full_string(AGI), "AGILITY") == 0);
    assert(strcmp(stat_full_string(CHA), "CHARISMA") == 0);
    assert(strcmp(stat_full_string(MAG), "MAGIC") == 0);
    assert(strcmp(stat_full_string(WIT), "WIT") == 0);
    assert(strcmp(stat_full_string(LUC), "LUCK") == 0);
    assert(strcmp(stat_full_string(STAT_COUNT), "ERROR") == 0);
    assert(strcmp(stat_full_string((enum stat_t)-1), "ERROR") == 0);
    assert(strcmp(stat_full_string((enum stat_t)99), "ERROR") == 0);

    assert(strcmp(stat_short_string(STR), "STR") == 0);
    assert(strcmp(stat_short_string(AGI), "AGI") == 0);
    assert(strcmp(stat_short_string(CHA), "CHA") == 0);
    assert(strcmp(stat_short_string(MAG), "MAG") == 0);
    assert(strcmp(stat_short_string(WIT), "WIT") == 0);
    assert(strcmp(stat_short_string(LUC), "LUC") == 0);
    assert(strcmp(stat_short_string(STAT_COUNT), "ERR") == 0);
    assert(strcmp(stat_short_string((enum stat_t)-1), "ERR") == 0);
    assert(strcmp(stat_short_string((enum stat_t)99), "ERR") == 0);
}

void test_requirement_strings(void) {
    assert(strcmp(requirement_full_string(NONE), "NONE") == 0);
    assert(strcmp(requirement_full_string(ZERO), "ZERO") == 0);
    assert(strcmp(requirement_full_string(LOW), "LOW") == 0);
    assert(strcmp(requirement_full_string(MIDDLE), "MIDDLE") == 0);
    assert(strcmp(requirement_full_string(HIGH), "HIGH") == 0);
    assert(strcmp(requirement_full_string(EXTREME), "EXTREME") == 0);
    assert(strcmp(requirement_full_string(REQUIREMENT_COUNT), "ERROR") == 0);
    assert(strcmp(requirement_full_string((enum requirement_t)-1), "ERROR") == 0);
    assert(strcmp(requirement_full_string((enum requirement_t)99), "ERROR") == 0);

    assert(strcmp(requirement_short_string(NONE), "NON") == 0);
    assert(strcmp(requirement_short_string(ZERO), "ZER") == 0);
    assert(strcmp(requirement_short_string(LOW), "LOW") == 0);
    assert(strcmp(requirement_short_string(MIDDLE), "MID") == 0);
    assert(strcmp(requirement_short_string(HIGH), "HIG") == 0);
    assert(strcmp(requirement_short_string(EXTREME), "EXT") == 0);
    assert(strcmp(requirement_short_string(REQUIREMENT_COUNT), "ERR") == 0);
    assert(strcmp(requirement_short_string((enum requirement_t)-1), "ERR") == 0);
    assert(strcmp(requirement_short_string((enum requirement_t)99), "ERR") == 0);
}

void test_requirement_logic(void) {
    assert(requirement_level(ZERO) == 0);
    assert(requirement_level(LOW) == 5);
    assert(requirement_level(MIDDLE) == 10);
    assert(requirement_level(HIGH) == 15);
    assert(requirement_level(EXTREME) == 20);
    assert(requirement_level(NONE) == 25);
    assert(requirement_level(REQUIREMENT_COUNT) == 0);
    assert(requirement_level((enum requirement_t)-1) == 0);
    assert(requirement_level((enum requirement_t)99) == 0);

    assert(next_requirement(NONE) == NONE);
    assert(next_requirement(ZERO) == LOW);
    assert(next_requirement(LOW) == MIDDLE);
    assert(next_requirement(MIDDLE) == HIGH);
    assert(next_requirement(HIGH) == EXTREME);
    assert(next_requirement(EXTREME) == EXTREME);
    assert(next_requirement(REQUIREMENT_COUNT) == NONE);
    assert(next_requirement((enum requirement_t)-1) == NONE);
    assert(next_requirement((enum requirement_t)99) == NONE);
}

int main(void) {
    test_stat_strings();
    test_requirement_strings();
    test_requirement_logic();

    printf("Tous les tests stat.c sont passés avec succès !\n");
    return 0;
}