#ifndef __EXALTEGRAAL_QUEST_H__
#define __EXALTEGRAAL_QUEST_H__

#include "stat.h"

/** The mean and deviation added to a stat check with gaussian
 *  deviation. */
#ifndef QUEST_MEAN
#define QUEST_MEAN 0.0f
#endif
#ifndef QUEST_DEVIATION
#define QUEST_DEVIATION 0.5f
#endif

/** The maximal (absolute) value for the result of a stat check */
#ifndef QUEST_MULTIPLIER
#define QUEST_MULTIPLIER 20.0f
#endif

/** The parameter used for the S-shape transform of a stat check */
#ifndef QUEST_TRANSFORM
#define QUEST_TRANSFORM 6.0f
#endif

/** The maximal number of slots of a quest. */
#ifndef QUEST_MAX_SLOTS
#define QUEST_MAX_SLOTS 2
#endif

/** The maximal duration of a quest. */
#ifndef QUEST_MAX_DURATION
#define QUEST_MAX_DURATION 2
#endif

/** The maximum possible score for a quest (after having done all the stat
 * checks). */
#ifndef QUEST_MAX_SCORE
#define QUEST_MAX_SCORE 100
#endif

/** Abstract struct representing a quest. A quest is identified by its
 *  name, its requirements, its duration and number of slots. */
struct quest_t;

/** Initializes the quests, given an optional integer parameter `option`
 * that can be used to select different quest pools. The parameter may as
 * well be ignored, in which case the default quest pool is used. */
void initialize_quests(unsigned int option);

/** Generate a random quest, that returns 1 to `is_valid_quest`. */
struct quest_t* generate_random_quest(unsigned int max_duration,
                                      unsigned int max_slots,
                                      unsigned int sum_difficulty);
/** Generate an invalid quest. This quest is a special quest that returns
 * `0` to `quest_is_valid`. */
struct quest_t* generate_invalid_quest();

/** Returns 1 if the quest is valid, 0 otherwise. */
int quest_is_valid(const struct quest_t* quest);

/** Returns the name of the quest, or "Invalid Quest" if the quest is invalid.
 */
const char* quest_name(const struct quest_t* quest);

/** Returns the requirement for a specific stat in the quest, or `NONE` if the
 * quest is invalid. */
enum requirement_t quest_requirement(const struct quest_t* quest,
                                     enum stat_t stat);

/** Returns the number of slots of the quest, or 0 if the quest is invalid. */
unsigned int quest_slots(const struct quest_t* quest);

/** Returns the level of the quest, or 0 if the quest is invalid. */
unsigned int quest_level(const struct quest_t* quest);

/** Returns the duration of the quest, or 0 if the quest is invalid. */
unsigned int quest_duration(const struct quest_t* quest);

/** Displays the contents of `quest` on the stdout. */
void quest_print(const struct quest_t* quest);

/** Mark the quest `quest` as completed. */
void quest_complete(struct quest_t* quest);

#endif  // __EXALTEGRAAL_QUEST_H__