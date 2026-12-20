#ifndef __EXALTEGRAAL_SCORE_H__
#define __EXALTEGRAAL_SCORE_H__

#include "stat.h"

/** Forward declarations for abstract structs used in prototypes. */
struct knight;
struct quest_t;

/** Applies an S-shape (tanh) transformation to the clamped stat score x. */
double transform_shape(double x);

/** Returns a uniform random noise value in [-1, 1]. */
float uniform(void);

/** Returns a Gaussian random noise value using QUEST_MEAN and
 *  QUEST_DEVIATION. */
float gaussian(void);

/** Returns 0.0f (no random noise). */
float no_noise(void);

/** Evaluates a knight's score for one stat value against requirement. */
double valid_stat(int value, enum requirement_t requirement);

/** Computes the overall score of knight for quest in [0, QUEST_MAX_SCORE]. */
unsigned int valid_quest(const struct knight* knight,
                         const struct quest_t* quest);

#endif  // __EXALTEGRAAL_SCORE_H__