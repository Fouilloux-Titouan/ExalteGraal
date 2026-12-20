#ifndef __EXALTEGRAAL_KNIGHTS_H__
#define __EXALTEGRAAL_KNIGHTS_H__

#include "objet.h"
#include "stat.h"

/** Abstract struct representing a knight. */
struct knight;

/** Generates a random knight initialized to knight_level. */
struct knight* knight_generate(int knight_level);

/** Generates an invalid knight that returns 0 to knight_is_valid. */
struct knight* knight_generate_invalid(void);

/** Equips o in the slot matching type on knight k. */
void knight_equip_objet(struct knight* k,
                        enum objet_type type,
                        const struct objet* o);

/** Unequips all objets currently equipped on knight k. */
void knight_unequip_all(struct knight* k);

/** Returns 1 if knight is valid, 0 otherwise. */
unsigned int knight_is_valid(const struct knight* knight);

/** Returns the name of k, or "/!\\ INVALID_KNIGHT /!\\" if invalid. */
const char* knight_name(const struct knight* k);

/** Returns the value of stat for k (including equipped objets),
 *  capped at STAT_MAX_VALUE, or 0 if k or stat is invalid. */
unsigned int knight_stat(const struct knight* k, enum stat_t stat);

/** Returns the total level of k (sum of all stats), or 0 if invalid. */
unsigned int knight_lvl(const struct knight* k);

/** Randomly improves one base statistic of k below STAT_MAX_VALUE. */
void knight_improve(struct knight* k);

/** Displays the contents of k on stdout. */
void knight_print(const struct knight* k);

/** Displays a compact representation of k on stdout. */
void knight_print_null(const struct knight* k);

#endif  // __EXALTEGRAAL_KNIGHTS_H__