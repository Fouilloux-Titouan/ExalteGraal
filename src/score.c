#include <math.h>
#include <stdlib.h>
#include <stdio.h>

#include "stat.h"
#include "quest.h"
#include "knights.h"
#include "score.h"

double transform_shape(double x) {
    double in_half = (double)QUEST_MULTIPLIER;
    double out_half = (double)QUEST_MULTIPLIER;
    double k = (double)QUEST_TRANSFORM;
    return out_half * tanh(x / k) / tanh(in_half / k);
}

float uniform(void) {
    return ((float)rand() / (float)RAND_MAX) * 2.0f - 1.0f;
}

float gaussian(void) {
    float u1 = (float)rand() / (float)RAND_MAX;
    float u2 = (float)rand() / (float)RAND_MAX;
    if (u1 < 1e-6f) {
        u1 = 1e-6f;
    }
    float z0 = sqrtf(-2.0f * logf(u1)) * cosf(2.0f * (float)M_PI * u2);
    return QUEST_MEAN + QUEST_DEVIATION * z0;
}

float no_noise(void) {
    return 0.0f;
}

double valid_stat(int value, const enum requirement_t requirement) {
    int req_level = (int)requirement_level(requirement);
    float random_dev;

    #if defined(UNIFORM_RANDOM_FUN)
    random_dev = uniform();
    #elif defined(GAUSSIAN_RANDOM_FUN)
    random_dev = gaussian();
    #else
    random_dev = no_noise();
    #endif

    double mid_score = (double)value - (double)req_level + (double)random_dev;
    double limit = (double)QUEST_MULTIPLIER;
    double clamped_score = fmin(limit, fmax(mid_score, -limit));

    #if defined(TANH_TRANSFORM_FUN)
    double result_score = transform_shape(clamped_score);
    #else
    double result_score = clamped_score;
    #endif

    return result_score;
}

unsigned int valid_quest(const struct knight *knight, const struct quest_t *quest) {
    if (!knight_is_valid(knight) || !quest_is_valid(quest)) {
        return 0;
    }

    double max_possible_score = 0.0;
    double stat_scores[STAT_COUNT] = {0.0};

    for (int s = 0; s < STAT_COUNT; s++) {
        enum requirement_t requirement = quest_requirement(quest, (enum stat_t)s);
        int overall_stat = (int)knight_stat(knight, (enum stat_t)s);

        if (requirement == NONE) {
            stat_scores[s] = 0.0;
        } else {
            stat_scores[s] = valid_stat(overall_stat, requirement);
            max_possible_score += (double)QUEST_MULTIPLIER;
        }
    }

    if (max_possible_score == 0.0) {
        return QUEST_MAX_SCORE;
    }

    double sum_scores = 0.0;
    for (int s = 0; s < STAT_COUNT; s++) {
        sum_scores += stat_scores[s];
    }
    if (sum_scores < 0.0) {
        sum_scores = 0.0;
    }

    unsigned int total_score = (unsigned int)((sum_scores / max_possible_score) * QUEST_MAX_SCORE);
    if (total_score > QUEST_MAX_SCORE) {
        total_score = QUEST_MAX_SCORE;
    }

    return total_score;
}