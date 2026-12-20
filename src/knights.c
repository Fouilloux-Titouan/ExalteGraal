#include <stdio.h>
#include <stdlib.h>

#include "knights.h"
#include "player.h"

#define NOM_CHEVALIER 25
#define MAX_KNIGHT (PLAYER_MAX_ENTITIES * NUM_PLAYERS)

struct knight {
    const char *name;
    unsigned int stats[STAT_COUNT];
    const struct objet *equipped[OBJET_TYPE_COUNT];
    int valid;
};

static const char *names[NOM_CHEVALIER] = {
    "Gauvain",     "Tristan",   "Arthur",      "Lancelot",    "Perceval",
    "Baudouin",    "Godefroy",  "Ulrich",      "Renaud",      "Bayard",
    "Yvain",       "Bohort",    "Galahad",     "Hector",      "Bedivere",
    "Kay",         "Tancrede",  "Roland",      "Olivier",     "Bertrand",
    "Du Guesclin", "William",   "Erec",        "Calogrenant", "Dagobert"
};

static struct knight knight_list[MAX_KNIGHT];
static struct knight invalid_knight = {"", {0, 0, 0, 0, 0, 0}, {NULL, NULL, NULL}, 0};

void knight_equip_objet(struct knight *k, enum objet_type type, const struct objet *o) {
    if (knight_is_valid(k) && type >= 0 && type < OBJET_TYPE_COUNT) {
        k->equipped[type] = o;
    }
}

void knight_unequip_all(struct knight *k) {
    if (!knight_is_valid(k)) {
        return;
    }
    for (int t = 0; t < OBJET_TYPE_COUNT; t++) {
        k->equipped[t] = NULL;
    }
}

struct knight *knight_generate(int knight_level) {
    for (int n = 0; n < MAX_KNIGHT; n++) {
        if (knight_list[n].valid) {
            continue;
        }
        struct knight *k = &knight_list[n];
        k->name = names[rand() % NOM_CHEVALIER];
        k->valid = 1;
        for (int i = 0; i < STAT_COUNT; i++) {
            k->stats[i] = 0;
        }
        knight_unequip_all(k);

        for (int i = 0; i < knight_level; i++) {
            knight_improve(k);
        }
        return k;
    }
    return knight_generate_invalid();
}

struct knight *knight_generate_invalid(void) {
    return &invalid_knight;
}

unsigned int knight_is_valid(const struct knight *knight) {
    return (knight != NULL) ? (unsigned int)knight->valid : 0;
}

const char *knight_name(const struct knight *k) {
    return knight_is_valid(k) ? k->name : "/!\\ INVALID_KNIGHT /!\\";
}

unsigned int knight_stat(const struct knight *k, enum stat_t stat) {
    if (!knight_is_valid(k) || stat < 0 || stat >= STAT_COUNT) {
        return 0;
    }

    unsigned int total = k->stats[stat];
    for (int t = 0; t < OBJET_TYPE_COUNT; t++) {
        total += objet_stat(k->equipped[t], stat);
    }
    return (total > STAT_MAX_VALUE) ? STAT_MAX_VALUE : total;
}

unsigned int knight_lvl(const struct knight *k) {
    if (!knight_is_valid(k)) {
        return 0;
    }

    unsigned int level = 0;
    for (int i = 0; i < STAT_COUNT; i++) {
        level += knight_stat(k, (enum stat_t)i);
    }
    return level;
}

void knight_improve(struct knight *k) {
    if (!knight_is_valid(k)) {
        return;
    }

    unsigned int base_lvl = 0;
    for (int i = 0; i < STAT_COUNT; i++) {
        base_lvl += k->stats[i];
    }
    if (base_lvl >= STAT_COUNT * STAT_MAX_VALUE) {
        return;
    }

    int i = rand() % STAT_COUNT;
    while (k->stats[i] >= STAT_MAX_VALUE) {
        i = rand() % STAT_COUNT;
    }
    k->stats[i]++;
}

void knight_print(const struct knight *k) {
    if (!knight_is_valid(k)) {
        printf("/!\\ INVALID_KNIGHT /!\\\n");
        return;
    }
    printf("    Nom : %s (Niveau : %u)  Strength : %u | Agility : %u | Charisma : %u | "
           "Magic : %u | Wit : %u | Luck : %u\n",
           k->name,
           knight_lvl(k),
           knight_stat(k, STR),
           knight_stat(k, AGI),
           knight_stat(k, CHA),
           knight_stat(k, MAG),
           knight_stat(k, WIT),
           knight_stat(k, LUC));
}

void knight_print_null(const struct knight *k) {
    if (knight_is_valid(k)) {
        printf("%s(N%u)", k->name, knight_lvl(k));
    } else {
        printf("INVALIDE");
    }
}