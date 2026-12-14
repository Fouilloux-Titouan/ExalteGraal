#ifndef __EXALTEGRAAL_OBJET_H
#define __EXALTEGRAAL_OBJET_H

#include "stat.h"

enum objet_type {
    ARME = 0,
    POTION,
    MONTURE,
    OBJET_TYPE_COUNT
};

// Abstract struct
struct objet;

// Generate a random objet of a given type and level
struct objet *objet_generate(enum objet_type type, int objet_level);

// Generate an invalid objet
struct objet *objet_generate_invalid(void);

// Verify if an objet is valid
unsigned int objet_is_valid(const struct objet *o);

// Return the name of an objet
const char *objet_name(const struct objet *o);

// Return stat of objet
unsigned int objet_stat(const struct objet *o, enum stat_t stat);

// Return turn reduction (only > 0 for MONTURE)
unsigned int objet_turn_reduction(const struct objet *o);

// Return the level of an objet (sum of stats + turn_reduction)
unsigned int objet_lvl(const struct objet *o);

// Print objet
void objet_print(const struct objet *o);

#endif // __EXALTEGRAAL_OBJET_H