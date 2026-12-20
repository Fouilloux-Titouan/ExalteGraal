#ifndef __EXALTEGRAAL_OBJET_H__
#define __EXALTEGRAAL_OBJET_H__

#include "stat.h"

/** Categories of equippable objets. */
enum objet_type {
    ARME = 0,
    POTION,
    MONTURE,
    OBJET_TYPE_COUNT
};

/** Abstract struct representing an equippable objet. */
struct objet;

/** Generates a random objet of category type initialized to objet_level. */
struct objet* objet_generate(enum objet_type type, int objet_level);

/** Generates an invalid objet that returns 0 to objet_is_valid. */
struct objet* objet_generate_invalid(void);

/** Returns 1 if o is valid, 0 otherwise. */
unsigned int objet_is_valid(const struct objet* o);

/** Returns the name of o, or "/!\\ INVALID_OBJET /!\\" if invalid. */
const char* objet_name(const struct objet* o);

/** Returns the bonus of o for stat, or 0 if invalid. */
unsigned int objet_stat(const struct objet* o, enum stat_t stat);

/** Returns the turn reduction of o (only > 0 for MONTURE), or 0. */
unsigned int objet_turn_reduction(const struct objet* o);

/** Returns the level of o (sum of stats and turn reduction), or 0 if invalid. */
unsigned int objet_lvl(const struct objet* o);

/** Displays the contents of o on stdout. */
void objet_print(const struct objet* o);

/** Displays a compact representation of o on stdout. */
void objet_print_null(const struct objet* o);

#endif  // __EXALTEGRAAL_OBJET_H__