#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "knights.h"
#include "objet.h"
#include "player.h"
#include "quest.h"
#include "quest_panel.h"
#include "stat.h"

void test_init_players(struct player** players) {
    assert(players != NULL);

    for (int p = 0; p < NUM_PLAYERS; p++) {
        char expected[PLAYER_NAME_LEN];
        snprintf(expected, sizeof(expected), "Player %d", p + 1);

        assert(strcmp(name_player(players, p), expected) == 0);
        assert(score_player(players, p) == 0);

        for (int k = 0; k < PLAYER_MAX_ENTITIES; k++) {
            assert(knight_is_valid(player_knight(players, p, k)) == 0);
            assert(player_entitie_occuped(players, p, k) == 0);
        }
        for (int t = 0; t < OBJET_TYPE_COUNT; t++) {
            for (int o = 0; o < PLAYER_MAX_ENTITIES; o++) {
                assert(player_objet_occuped(players, p, t, o) == 0);
            }
        }
    }
}

void test_score_and_occupancy_helpers(struct player** players) {
    add_score_player(players, 0, 15);
    assert(score_player(players, 0) == 15);

    dec_entitie_occuped(players, 0, 0);
    assert(player_entitie_occuped(players, 0, 0) == 0);

    dec_objet_occuped(players, 0, ARME, 0);
    assert(player_objet_occuped(players, 0, ARME, 0) == 0);
}

void test_add_knights_and_difficulty(struct player** players) {
    add_knight_to_player_if_needed(players, 1);
    for (int p = 0; p < NUM_PLAYERS; p++) {
        assert(knight_is_valid(player_knight(players, p, 0)) == 1);
        assert(knight_lvl(player_knight(players, p, 0)) == 1);
        for (int k = 1; k < PLAYER_MAX_ENTITIES; k++) {
            assert(knight_is_valid(player_knight(players, p, k)) == 0);
        }
    }
    assert(compute_turn_difficulty(players) == 0);

    for (int i = 1; i < PLAYER_MAX_ENTITIES; i++) {
        add_knight_to_player_if_needed(players, i + 1);
        for (int p = 0; p < NUM_PLAYERS; p++) {
            assert(knight_is_valid(player_knight(players, p, i)) == 1);
            assert(knight_lvl(player_knight(players, p, i)) == (unsigned int)(i + 1));
        }
    }

    struct knight* saved[NUM_PLAYERS][PLAYER_MAX_ENTITIES];
    unsigned int saved_lvl[NUM_PLAYERS][PLAYER_MAX_ENTITIES];
    for (int p = 0; p < NUM_PLAYERS; p++) {
        for (int k = 0; k < PLAYER_MAX_ENTITIES; k++) {
            saved[p][k] = player_knight(players, p, k);
            saved_lvl[p][k] = knight_lvl(saved[p][k]);
        }
    }

    add_knight_to_player_if_needed(players, 10);
    for (int p = 0; p < NUM_PLAYERS; p++) {
        for (int k = 0; k < PLAYER_MAX_ENTITIES; k++) {
            assert(player_knight(players, p, k) == saved[p][k]);
            assert(knight_lvl(player_knight(players, p, k)) == saved_lvl[p][k]);
        }
    }
}

void test_affectations_and_turn_resolution(struct player** players) {
    initialize_quests(0);
    struct quest_board* board = generate_quest_board();
    fill_quest_board(board, 0);

    unsigned int score_before[NUM_PLAYERS];
    for (int p = 0; p < NUM_PLAYERS; p++) {
        score_before[p] = score_player(players, p);
    }

    affectations(players, board);

    int started = 0;
    int tracked[BOARD_MAX_QUESTS] = {0};
    int seen_knight[NUM_PLAYERS][PLAYER_MAX_ENTITIES] = {0};
    int seen_obj[NUM_PLAYERS][OBJET_TYPE_COUNT][PLAYER_MAX_ENTITIES] = {0};
    unsigned int expected_gain[NUM_PLAYERS] = {0};
    unsigned int max_rem = 0;

    for (int i = 0; i < BOARD_MAX_QUESTS; i++) {
        if (!quest_in_progress(board, i)) {
            continue;
        }
        started++;
        tracked[i] = 1;

        const struct quest_t* q = return_quest(board, i);
        unsigned int slots = quest_slots(q);
        unsigned int rem = quest_remaining_duration(board, i);
        assert(slots >= 1 && slots <= QUEST_MAX_SLOTS);
        assert(rem >= 1 && rem <= quest_duration(q));
        if (rem > max_rem) {
            max_rem = rem;
        }

        int has_winner = 0;
        for (int p = 0; p < NUM_PLAYERS; p++) {
            if (!quest_is_winner(board, i, p)) {
                continue;
            }
            has_winner = 1;
            unsigned int sc = quest_winner_score(board, i, p);
            assert(sc > 0 && sc <= (unsigned int)(QUEST_MAX_SCORE * slots));
            expected_gain[p] += sc;

            for (unsigned int s = 0; s < slots; s++) {
                int k = return_assignement_player_knight(board, p, i, (int)s);
                assert(k >= 0 && k < PLAYER_MAX_ENTITIES);
                assert(knight_is_valid(player_knight(players, p, k)) == 1);
                assert(!seen_knight[p][k]);
                seen_knight[p][k] = 1;
                assert((unsigned int)player_entitie_occuped(players, p, k) == rem);

                for (int t = 0; t < OBJET_TYPE_COUNT; t++) {
                    int o = return_assignement_player_objet(board, p, i, (int)s, t);
                    if (o >= 0) {
                        assert(o < PLAYER_MAX_ENTITIES);
                        assert(!seen_obj[p][t][o]);
                        seen_obj[p][t][o] = 1;
                        assert((unsigned int)player_objet_occuped(players, p, t, o) == rem);
                    }
                }
            }
        }
        assert(has_winner == 1);
    }
    assert(started >= 1);

    for (unsigned int step = 0; step < max_rem; step++) {
        int prev_k[NUM_PLAYERS][PLAYER_MAX_ENTITIES];
        int prev_o[NUM_PLAYERS][OBJET_TYPE_COUNT][PLAYER_MAX_ENTITIES];

        for (int p = 0; p < NUM_PLAYERS; p++) {
            for (int k = 0; k < PLAYER_MAX_ENTITIES; k++) {
                prev_k[p][k] = player_entitie_occuped(players, p, k);
            }
            for (int t = 0; t < OBJET_TYPE_COUNT; t++) {
                for (int o = 0; o < PLAYER_MAX_ENTITIES; o++) {
                    prev_o[p][t][o] = player_objet_occuped(players, p, t, o);
                }
            }
        }

        manage_turn(board, players);

        for (int p = 0; p < NUM_PLAYERS; p++) {
            for (int k = 0; k < PLAYER_MAX_ENTITIES; k++) {
                int expected_occ = (prev_k[p][k] > 0) ? (prev_k[p][k] - 1) : 0;
                assert(player_entitie_occuped(players, p, k) == expected_occ);
            }
            for (int t = 0; t < OBJET_TYPE_COUNT; t++) {
                for (int o = 0; o < PLAYER_MAX_ENTITIES; o++) {
                    int expected_occ = (prev_o[p][t][o] > 0) ? (prev_o[p][t][o] - 1) : 0;
                    assert(player_objet_occuped(players, p, t, o) == expected_occ);
                }
            }
        }
    }

    for (int i = 0; i < BOARD_MAX_QUESTS; i++) {
        if (tracked[i]) {
            assert(quest_in_progress(board, i) == 0);
            assert(quest_is_valid(return_quest(board, i)) == 0);
        }
    }
    for (int p = 0; p < NUM_PLAYERS; p++) {
        assert(score_player(players, p) == score_before[p] + expected_gain[p]);
    }
}

void test_affectations_ineligible_and_difficulty_tiers(struct player** players) {
    unsigned int min_avg = STAT_COUNT * STAT_MAX_VALUE;
    for (int p = 0; p < NUM_PLAYERS; p++) {
        unsigned int target = (p == 0) ? 10 : 15;
        unsigned int max_lvl = (unsigned int)(STAT_COUNT * STAT_MAX_VALUE);
        if (target > max_lvl) {
            target = max_lvl;
        }
        unsigned int sum = 0;
        for (int k = 0; k < PLAYER_MAX_ENTITIES; k++) {
            struct knight* kn = player_knight(players, p, k);
            while (knight_lvl(kn) < target) {
                knight_improve(kn);
            }
            sum += knight_lvl(kn);
        }
        unsigned int avg = sum / PLAYER_MAX_ENTITIES;
        if (avg < min_avg) {
            min_avg = avg;
        }
    }
    assert(compute_turn_difficulty(players) == 5 * (min_avg / 5));

    initialize_quests(0);
    struct quest_board* board = generate_quest_board();
    fill_quest_board(board, 0);

    affectations(players, board);
    for (int i = 0; i < BOARD_MAX_QUESTS; i++) {
        assert(quest_in_progress(board, i) == 0);
    }
    for (int p = 0; p < NUM_PLAYERS; p++) {
        for (int k = 0; k < PLAYER_MAX_ENTITIES; k++) {
            assert(player_entitie_occuped(players, p, k) == 0);
        }
        for (int t = 0; t < OBJET_TYPE_COUNT; t++) {
            for (int o = 0; o < PLAYER_MAX_ENTITIES; o++) {
                assert(player_objet_occuped(players, p, t, o) == 0);
            }
        }
    }
}

int main(void) {
    srand(42);
    struct player** players = init_players();

    test_init_players(players);
    test_score_and_occupancy_helpers(players);
    test_add_knights_and_difficulty(players);
    test_affectations_and_turn_resolution(players);
    test_affectations_ineligible_and_difficulty_tiers(players);

    printf("Tous les tests player.c sont passés avec succès !\n");
    return 0;
}