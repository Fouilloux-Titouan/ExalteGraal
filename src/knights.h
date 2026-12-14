#ifndef __EXALTEGRAAL_KNIGHTS_H
#define __EXALTEGRAAL_KNIGHTS_H

#include "stat.h"
#include "objet.h"

// Abstract struct
struct knight;

// Generate a random knight
struct knight *knight_generate(int knight_level);

// Generate an invalid knight
struct knight *knight_generate_invalid(void);

// Mark a knight as used/unused in the static pool
void knight_set_used(struct knight *k, int used);

// Equip or unequip objets on a knight
void knight_equip_objet(struct knight *k, enum objet_type type, const struct objet *o);
void knight_unequip_all(struct knight *k);

// Verify if a knight is valid
unsigned int knight_is_valid(const struct knight *knight);

// Return the name of a knight
const char *knight_name(const struct knight *k);

// Return stat of knight (including equipped objets)
unsigned int knight_stat(const struct knight *k, enum stat_t stat);

// Return the level of a knight
unsigned int knight_lvl(const struct knight *k);

// Improve one random statistic of a knight
void knight_improve(struct knight *k);

// Print knight
void knight_print(const struct knight *k);

#endif // __EXALTEGRAAL_KNIGHTS_H