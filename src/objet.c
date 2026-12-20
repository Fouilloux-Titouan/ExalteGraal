#include <stdio.h>
#include <stdlib.h>

#include "objet.h"

#define NOM_OBJET 10
#define MAX_OBJET 64

struct objet {
    const char *name;
    enum objet_type type;
    unsigned int stats[STAT_COUNT];
    unsigned int turn_reduction;
    int valid;
};

static const char *names[OBJET_TYPE_COUNT][NOM_OBJET] = {
    {
        "Durendal", "Excalibur", "Glamdring", "Clarent", "Pridwen",
        "Zulfiqar", "Kusanagi", "Hallebarde", "Masse", "Fourchette"
    },
    {
        "Breuvage", "Philtre", "Remede", "Sinapisme", "Embrocation",
        "Soupe", "Elixir", "Tisane", "Nectar", "Decoction"
    },
    {
        "Destrier", "Canasson", "Palefroi", "Pegase", "Hippogriffe",
        "Licorne", "Mule", "Coursier", "Griffon", "Batmobile"
    }
};

static struct objet objet_list[MAX_OBJET];
static struct objet invalid_objet = {"", ARME, {0, 0, 0, 0, 0, 0}, 0, 0};

struct objet *objet_generate(enum objet_type type, int objet_level) {
    for (int n = 0; n < MAX_OBJET; n++) {
        if (objet_list[n].valid) {
            continue;
        }
        struct objet *o = &objet_list[n];
        o->type = type;
        o->name = names[type][rand() % NOM_OBJET];
        o->turn_reduction = 0;
        for (int i = 0; i < STAT_COUNT; i++) {
            o->stats[i] = 0;
        }
        o->valid = 1;

        int nb_choix = (type == MONTURE) ? (STAT_COUNT + 1) : STAT_COUNT;
        int max_lvl = STAT_COUNT * STAT_MAX_VALUE + ((type == MONTURE) ? 3 : 0);
        if (objet_level > max_lvl) {
            objet_level = max_lvl;
        }

        for (int i = 0; i < objet_level; i++) {
            int c = rand() % nb_choix;
            while ((c < STAT_COUNT && o->stats[c] >= STAT_MAX_VALUE) ||
                   (c == STAT_COUNT && o->turn_reduction >= 3)) {
                c = rand() % nb_choix;
            }
            if (c < STAT_COUNT) {
                o->stats[c]++;
            } else {
                o->turn_reduction++;
            }
        }
        return o;
    }
    return objet_generate_invalid();
}

struct objet *objet_generate_invalid(void) {
    return &invalid_objet;
}

unsigned int objet_is_valid(const struct objet *o) {
    return o != NULL && o->valid;
}

const char *objet_name(const struct objet *o) {
    return objet_is_valid(o) ? o->name : "/!\\ INVALID_OBJET /!\\";
}

unsigned int objet_stat(const struct objet *o, enum stat_t stat) {
    if (objet_is_valid(o) && stat < STAT_COUNT) {
        return o->stats[stat];
    }
    return 0;
}

unsigned int objet_turn_reduction(const struct objet *o) {
    return (objet_is_valid(o) && o->type == MONTURE) ? o->turn_reduction : 0;
}

unsigned int objet_lvl(const struct objet *o) {
    if (!objet_is_valid(o)) {
        return 0;
    }
    unsigned int level = o->turn_reduction;
    for (int i = 0; i < STAT_COUNT; i++) {
        level += o->stats[i];
    }
    return level;
}

void objet_print(const struct objet *o) {
    if (!objet_is_valid(o)) {
        printf("/!\\ INVALID_OBJET /!\\\n");
        return;
    }
    printf("    Nom : %s (Niveau : %u)  ", o->name, objet_lvl(o));
    for (int s = 0; s < STAT_COUNT; s++) {
        printf("%s : %u%s",
               stat_short_string((enum stat_t)s),
               o->stats[s],
               (s < STAT_COUNT - 1) ? " | " : "");
    }
    if (o->type == MONTURE) {
        printf(" | Reduction : %u", o->turn_reduction);
    }
    printf("\n");
}

void objet_print_null(const struct objet *o) {
    if (!objet_is_valid(o)) {
        printf("INVALIDE");
        return;
    }
    if (o->type == MONTURE && o->turn_reduction > 0) {
        printf("%s(N%u,R%u)", o->name, objet_lvl(o), o->turn_reduction);
    } else {
        printf("%s(N%u)", o->name, objet_lvl(o));
    }
}