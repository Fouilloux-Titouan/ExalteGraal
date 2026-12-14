#ifndef EXALTEGRAAL_SCORE_H
#define EXALTEGRAAL_SCORE_H

#include "stat.h"

/* Forward declarations for structs used in prototypes */
struct knight;
struct quest_t;

/* Applies a sigmoid transformation to the raw score */
double transform_shape(double x);

/* Random noise generators */
float uniform(void);
float gaussian(void);
float no_noise(void);

/* Evaluates a knight's score for one stat against a requirement */
double valid_stat(int value, enum requirement_t requirement);

/* Computes the overall score of a knight for a given quest */
unsigned int valid_quest(const struct knight *knight, const struct quest_t *quest);

#endif 