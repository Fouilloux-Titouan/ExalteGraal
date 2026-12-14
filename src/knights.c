#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "knights.h"
#include "player.h"

#define NOM_CHEVALIER 25
#define MAX_KNIGHT (PLAYER_MAX_ENTITIES * NUM_PLAYERS)

struct knight {
    const char *name;
    unsigned int stats[STAT_COUNT];
    const struct objet *equipped[OBJET_TYPE_COUNT];
    int valid;
    int in_use;
};

static const char *names[NOM_CHEVALIER] = {
    "Gauvain",
    "Tristan",
    "Arthur",
    "Lancelot",
    "Perceval",
    "Baudouin",
    "Godefroy",
    "Ulrich",
    "Renaud",
    "Bayard",
    "Yvain",
    "Bohort",
    "Galahad",
    "Hector",
    "Bedivere",
    "Kay",
    "Tancrede",
    "Roland",
    "Olivier",
    "Bertrand",
    "Du Guesclin",
    "William",
    "Erec",
    "Calogrenant",
    "Dagobert"
};

static struct knight knight_list[MAX_KNIGHT];
static struct knight invalid_knight = {"", {0, 0, 0, 0, 0, 0}, {NULL, NULL, NULL}, 0, 0};

void knight_set_used(struct knight *k, int used) {
    if (knight_is_valid(k)) {
        k->in_use = used;
    }
}

void knight_equip_objet(struct knight *k, enum objet_type type, const struct objet *o) {
    if (knight_is_valid(k) && type >= 0 && type < OBJET_TYPE_COUNT) {
        k->equipped[type] = o;
    }
}

void knight_unequip_all(struct knight *k) {
    if (knight_is_valid(k)) {
        for (int t = 0; t < OBJET_TYPE_COUNT; t++) {
            k->equipped[t] = NULL;
        }
    }
}

struct knight *knight_generate(int knight_level) {
    for (int n = 0; n < MAX_KNIGHT; n++) {
        if (!knight_list[n].valid) {
            struct knight *k = &knight_list[n];
            k->name = names[rand() % NOM_CHEVALIER];
            k->valid = 1;
            k->in_use = 1;
            for (int i = 0; i < STAT_COUNT; i++) {
                k->stats[i] = 0;
            }
            knight_unequip_all(k);

            for (int i = 0; i < knight_level; i++) {
                knight_improve(k);
            }
            return k;
        }
    }
    return knight_generate_invalid();
}

struct knight *knight_generate_invalid(void) {
    return &invalid_knight;
}

unsigned int knight_is_valid(const struct knight *knight) {
    if (knight == NULL) {
        return 0;
    }
    return knight->valid;
}

const char *knight_name(const struct knight *k) {
    if (knight_is_valid(k)) {
        return k->name;
    }
    return "/!\\ INVALID_KNIGHT /!\\";
}

unsigned int knight_stat(const struct knight *k, enum stat_t stat) {
    if (knight_is_valid(k) && stat >= 0 && stat < STAT_COUNT) {
        unsigned int total = k->stats[stat];
        for (int t = 0; t < OBJET_TYPE_COUNT; t++) {
            total += objet_stat(k->equipped[t], stat);
        }
        return (total > STAT_MAX_VALUE) ? STAT_MAX_VALUE : total;
    }
    return 0;
}

unsigned int knight_lvl(const struct knight *k) {
    if (knight_is_valid(k)) {
        unsigned int level = 0;
        for (int i = 0; i < STAT_COUNT; i++) {
            level += knight_stat(k, i);
        }
        return level;
    }
    return 0;
}

void knight_improve(struct knight *k) {
    if (knight_is_valid(k)) {
        unsigned int base_lvl = 0;
        for (int i = 0; i < STAT_COUNT; i++) {
            base_lvl += k->stats[i];
        }
        if (base_lvl < STAT_COUNT * STAT_MAX_VALUE) {
            int i = rand() % STAT_COUNT;
            while (k->stats[i] >= STAT_MAX_VALUE) {
                i = rand() % STAT_COUNT;
            }
            k->stats[i]++;
        }
    }
}

void knight_print(const struct knight *k) {
    if (knight_is_valid(k)) {
        printf("    Nom : %s (Niveau : %u)  Strength : %u | Agility : %u | Charisma : %u | Magic : %u | Wit : %u | Luck : %u\n",
               k->name,
               knight_lvl(k),
               knight_stat(k, STR),
               knight_stat(k, AGI),
               knight_stat(k, CHA),
               knight_stat(k, MAG),
               knight_stat(k, WIT),
               knight_stat(k, LUC));
    } else {
        printf("/!\\ INVALID_KNIGHT /!\\\n");
    }
}