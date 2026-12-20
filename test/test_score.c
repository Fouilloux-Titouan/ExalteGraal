#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#include "knights.h"
#include "player.h"
#include "quest.h"
#include "score.h"
#include "stat.h"

void test_transform_shape(void) {
    double limit = (double)QUEST_MULTIPLIER;

    assert(fabs(transform_shape(0.0)) < 1e-9);
    assert(fabs(transform_shape(limit) - limit) < 1e-9);
    assert(fabs(transform_shape(-limit) + limit) < 1e-9);

    assert(fabs(transform_shape(-5.0) + transform_shape(5.0)) < 1e-9);
    assert(fabs(transform_shape(-10.0) + transform_shape(10.0)) < 1e-9);

    assert(transform_shape(-15.0) < transform_shape(-5.0));
    assert(transform_shape(-5.0) < transform_shape(0.0));
    assert(transform_shape(0.0) < transform_shape(5.0));
    assert(transform_shape(5.0) < transform_shape(15.0));
}

void test_noise_generators(void) {
    assert(no_noise() == 0.0f);

    float u_min = 10.0f;
    float u_max = -10.0f;
    for (int i = 0; i < 1000; i++) {
        float u = uniform();
        assert(u >= -1.0f && u <= 1.0f);
        if (u < u_min) {
            u_min = u;
        }
        if (u > u_max) {
            u_max = u;
        }
    }
    assert(u_min < 0.0f && u_max > 0.0f);

    const int n = 2000;
    double sum = 0.0;
    float g_min = 1e9f;
    float g_max = -1e9f;
    for (int i = 0; i < n; i++) {
        float g = gaussian();
        assert(isfinite(g));
        sum += (double)g;
        if (g < g_min) {
            g_min = g;
        }
        if (g > g_max) {
            g_max = g;
        }
    }
    double mean = sum / (double)n;
    double tol = 5.0 * fabs((double)QUEST_DEVIATION) / sqrt((double)n) + 1e-4;
    assert(fabs(mean - (double)QUEST_MEAN) <= tol);
    if (QUEST_DEVIATION > 0.0f) {
        assert(g_min < QUEST_MEAN && g_max > QUEST_MEAN);
    }
}

void test_valid_stat(void) {
    double limit = (double)QUEST_MULTIPLIER;
    enum requirement_t reqs[] = {ZERO, LOW, MIDDLE, HIGH, EXTREME};
    int values[] = {-10, 0, 5, 10, 15, 20, 30};

    for (int r = 0; r < 5; r++) {
        for (int v = 0; v < 7; v++) {
            double sc = valid_stat(values[v], reqs[r]);
            assert(sc >= -limit - 1e-6 && sc <= limit + 1e-6);
        }
    }

    assert(fabs(valid_stat(1000, ZERO) - limit) < 1e-6);
    assert(fabs(valid_stat(-1000, EXTREME) + limit) < 1e-6);

#if !defined(UNIFORM_RANDOM_FUN) && !defined(GAUSSIAN_RANDOM_FUN)
    assert(fabs(valid_stat(10, MIDDLE)) < 1e-9);
#if defined(TANH_TRANSFORM_FUN)
    assert(fabs(valid_stat(15, MIDDLE) - transform_shape(5.0)) < 1e-9);
    assert(fabs(valid_stat(5, MIDDLE) - transform_shape(-5.0)) < 1e-9);
#else
    assert(fabs(valid_stat(15, MIDDLE) - 5.0) < 1e-9);
    assert(fabs(valid_stat(5, MIDDLE) + 5.0) < 1e-9);
#endif
#endif
}

void test_valid_quest(void) {
    initialize_quests(0);
    struct quest_t* inv_q = generate_invalid_quest();
    struct knight* inv_k = knight_generate_invalid();
    struct knight* k0 = knight_generate(0);
    struct quest_t* q_none = generate_random_quest(1, 1, STAT_COUNT * requirement_level(NONE));

    assert(valid_quest(inv_k, q_none) == 0);
    assert(valid_quest(k0, inv_q) == 0);
    assert(valid_quest(inv_k, inv_q) == 0);
    assert(valid_quest(k0, q_none) == QUEST_MAX_SCORE);

    initialize_quests(0);
    struct quest_t* q_zero = generate_random_quest(1, 1, 0);
    unsigned int s0 = valid_quest(k0, q_zero);
    assert(s0 <= QUEST_MAX_SCORE);
#if !defined(UNIFORM_RANDOM_FUN) && !defined(GAUSSIAN_RANDOM_FUN)
    assert(s0 == 0);
#endif

    initialize_quests(0);
    struct quest_t* q_ext = generate_random_quest(1, 1, STAT_COUNT * requirement_level(EXTREME));
    assert(valid_quest(k0, q_ext) == 0);

    if (PLAYER_MAX_ENTITIES * NUM_PLAYERS >= 2) {
        struct knight* k_max = knight_generate(STAT_COUNT * STAT_MAX_VALUE);
        unsigned int s_max = valid_quest(k_max, q_zero);
        assert(s_max <= QUEST_MAX_SCORE);
#if !defined(UNIFORM_RANDOM_FUN) && !defined(GAUSSIAN_RANDOM_FUN)
        if (STAT_MAX_VALUE >= QUEST_MULTIPLIER) {
            assert(s_max == QUEST_MAX_SCORE);
        }
#endif
    }
}

int main(void) {
    srand(42);
    test_transform_shape();
    test_noise_generators();
    test_valid_stat();
    test_valid_quest();

    printf("Tous les tests score.c sont passés avec succès !\n");
    return 0;
}