#include <stdio.h>
#include <stdlib.h>

#include "player.h"
#include "quest.h"
#include "stat.h"

#define NBE_NAME_FOR_QUEST 25
#define NBE_MAX_QUEST (PLAYER_MAX_ENTITIES * NUM_PLAYERS)

static const char *name_quests[NBE_NAME_FOR_QUEST] = {
    "La forêt enchantée",
    "La taverne",
    "Les abysses",
    "Le donjon du dragon noir",
    "Le secret des ruines oubliées",
    "L'attaque des gobelins",
    "Le temple de la lune",
    "La mine maudite",
    "Le vol du grimoire",
    "Le sommet des géants",
    "Le marais des murmures",
    "La revanche du nécromancien",
    "Le pont des soupirs",
    "L'antre de l'araignée géante",
    "La cité engloutie",
    "Le trésor du capitaine borgne",
    "La tour de l'alchimiste fou",
    "Le val des ombres",
    "La crypte des mille et une nuits",
    "L'épreuve du guerrier céleste",
    "Le village assiégé",
    "Les catacombes sanglantes",
    "La source de jouvence éternelle",
    "Le labyrinthe du minotaure",
    "Le sanctuaire du phénix"
};

struct quest_t {
    const char *name;
    enum requirement_t requirements[STAT_COUNT];
    unsigned int duration;
    unsigned int number_of_slots;
    int valid;
    int completed;
};

static struct quest_t list_of_quests[NBE_MAX_QUEST];

static struct quest_t invalid_quest = {
    "Invalid Quest",
    {NONE, NONE, NONE, NONE, NONE, NONE},
    0,
    0,
    0,
    0
};

void initialize_quests(unsigned int option) {
    (void)option;
    for (int i = 0; i < NBE_MAX_QUEST; i++) {
        list_of_quests[i] = invalid_quest;
    }
}

unsigned int index_of_quest(void) {
    for (int i = 0; i < NBE_MAX_QUEST; i++) {
        if (!quest_is_valid(&list_of_quests[i])) {
            return i;
        }
    }
    return NBE_MAX_QUEST + 1;
}

struct quest_t *generate_random_quest(unsigned int max_duration,
                                      unsigned int max_slots,
                                      unsigned int sum_difficulty) {
    unsigned int index = index_of_quest();
    if (index >= NBE_MAX_QUEST) {
        return &invalid_quest;
    }

    struct quest_t *q = &list_of_quests[index];
    q->name = name_quests[rand() % NBE_NAME_FOR_QUEST];
    q->duration = (max_duration > 0) ? (rand() % max_duration) + 1 : 1;
    q->number_of_slots = (max_slots > 0) ? (rand() % max_slots) + 1 : 1;
    q->valid = 1;
    q->completed = 0;

    unsigned int max_lvl = STAT_COUNT * requirement_level(NONE);
    unsigned int max_extreme_lvl = STAT_COUNT * requirement_level(EXTREME);
    if (sum_difficulty > max_lvl) {
        sum_difficulty = max_lvl;
    }

    for (int i = 0; i < STAT_COUNT; i++) {
        q->requirements[i] = ZERO;
    }

    while (quest_level(q) < sum_difficulty) {
        int s = rand() % STAT_COUNT;
        if (q->requirements[s] != EXTREME && q->requirements[s] != NONE) {
            q->requirements[s] = next_requirement(q->requirements[s]);
        } else if (q->requirements[s] == EXTREME && sum_difficulty > max_extreme_lvl) {
            q->requirements[s] = NONE;
        }
    }
    return q;
}

struct quest_t *generate_invalid_quest(void) {
    return &invalid_quest;
}

int quest_is_valid(const struct quest_t *quest) {
    return quest->valid;
}

const char *quest_name(const struct quest_t *quest) {
    return quest_is_valid(quest) ? quest->name : "Invalid Quest";
}

enum requirement_t quest_requirement(const struct quest_t *quest, enum stat_t stat) {
    if (quest_is_valid(quest) && stat < STAT_COUNT) {
        return quest->requirements[stat];
    }
    return NONE;
}

unsigned int quest_slots(const struct quest_t *quest) {
    return quest_is_valid(quest) ? quest->number_of_slots : 0;
}

unsigned int quest_duration(const struct quest_t *quest) {
    return quest_is_valid(quest) ? quest->duration : 0;
}

unsigned int quest_level(const struct quest_t *quest) {
    if (!quest_is_valid(quest)) {
        return 0;
    }

    unsigned int sum = 0;
    for (int i = 0; i < STAT_COUNT; i++) {
        sum += requirement_level(quest->requirements[i]);
    }
    return sum;
}

void quest_complete(struct quest_t *quest) {
    if (quest_is_valid(quest)) {
        quest->completed = 1;
        quest->valid = 0;
    }
}

void quest_print(const struct quest_t *quest) {
    if (!quest_is_valid(quest)) {
        printf("/!\\ INVALID_QUEST /!\\\n");
        return;
    }
    printf("Quête : %s (Niveau : %u, Durée : %u, Places : %u)   ",
           quest_name(quest), quest_level(quest), quest_duration(quest), quest_slots(quest));
    for (int s = 0; s < STAT_COUNT; s++) {
        printf("%s : %s%s",
               stat_short_string((enum stat_t)s),
               requirement_short_string(quest_requirement(quest, (enum stat_t)s)),
               (s < STAT_COUNT - 1) ? " | " : "\n");
    }
}