#ifndef __EXALTEGRAAL_STAT_H__
#define __EXALTEGRAAL_STAT_H__

/** The minimal value is 0, the maximal value is 20. */
#define STAT_MIN_VALUE 0
#define STAT_MAX_VALUE 20

/** The different type of stats used in the game. */
enum stat_t {
  STR = 0,
  AGI = 1,
  CHA = 2,
  MAG = 3,
  WIT = 4,
  LUC = 5,
  STAT_COUNT = 6,
};

/** Returns the string representation of the stat `stat`. */
const char* stat_full_string(enum stat_t stat);

/** Returns the short string representation of the stat `stat`,
 * usually 3 characters long. */
const char* stat_short_string(enum stat_t stat);

/** The different type of requirements used in the game. */
enum requirement_t {
  NONE = 0,
  ZERO = 1,
  LOW = 2,
  MIDDLE = 3,
  HIGH = 4,
  EXTREME = 5,
  REQUIREMENT_COUNT = 6,
};

/** Returns the string representation of the requirement `requirement`. */
const char* requirement_full_string(enum requirement_t requirement);
/** Returns the short string representation of the requirement `requirement`,
 * usually 3 characters long. */
const char* requirement_short_string(enum requirement_t requirement);

/** Returns the level of a requirement, i.e the approximate stat value
 * needed to meet the requirement. */
unsigned int requirement_level(enum requirement_t requirement);
/** Returns the next requirement in the order of increasing difficulty.
 * If the input is NONE, it returns NONE.
 * If the input is EXTREME, it returns EXTREME. */
enum requirement_t next_requirement(enum requirement_t requirement);

#endif  // __EXALTEGRAAL_STAT_H__