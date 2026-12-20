#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

#include "player.h"
#include "quest.h"
#include "quest_panel.h"
#include "stat.h"

void test_generate_and_fill_board(void) {
    initialize_quests(0);
    struct quest_board* board = generate_quest_board();
    assert(board != NULL);

    for (int i = 0; i < BOARD_MAX_QUESTS; i++) {
        assert(quest_is_valid(return_quest(board, i)) == 0);
        assert(quest_in_progress(board, i) == 0);
        assert(quest_remaining_duration(board, i) == 0);
        for (int p = 0; p < NUM_PLAYERS; p++) {
            assert(quest_is_winner(board, i, p) == 0);
            assert(quest_winner_score(board, i, p) == 0);
            for (int s = 0; s < QUEST_MAX_SLOTS; s++) {
                assert(return_assignement_player_knight(board, p, i, s) == -1);
                for (int t = 0; t < OBJET_TYPE_COUNT; t++) {
                    assert(return_assignement_player_objet(board, p, i, s, t) == -1);
                }
            }
        }
    }

    fill_quest_board(board, 5);
    struct quest_t* saved[BOARD_MAX_QUESTS];
    for (int i = 0; i < BOARD_MAX_QUESTS; i++) {
        saved[i] = return_quest(board, i);
        assert(quest_is_valid(saved[i]) == 1);
        assert(quest_level(saved[i]) == 5);
        assert(quest_in_progress(board, i) == 0);
        assert(quest_remaining_duration(board, i) == quest_duration(saved[i]));
    }

    fill_quest_board(board, 15);
    for (int i = 0; i < BOARD_MAX_QUESTS; i++) {
        assert(return_quest(board, i) == saved[i]);
        assert(quest_level(return_quest(board, i)) == 5);
    }
}

void test_setters_and_getters(void) {
    initialize_quests(0);
    struct quest_board* board = generate_quest_board();
    fill_quest_board(board, 0);

    start_quest_on_board(board, 0, 2);
    assert(quest_in_progress(board, 0) == 1);
    assert(quest_remaining_duration(board, 0) == 2);

    set_quest_winner(board, 0, 0, 42);
    assert(quest_is_winner(board, 0, 0) == 1);
    assert(quest_winner_score(board, 0, 0) == 42);
    if (NUM_PLAYERS >= 2) {
        assert(quest_is_winner(board, 0, 1) == 0);
    }

    assignement_player_knight(board, 0, 0, 0, 1);
    assert(return_assignement_player_knight(board, 0, 0, 0) == 1);

    assignement_player_objet(board, 0, 0, 0, ARME, 1);
    assignement_player_objet(board, 0, 0, 0, POTION, 0);
    assignement_player_objet(board, 0, 0, 0, MONTURE, 1);
    assert(return_assignement_player_objet(board, 0, 0, 0, ARME) == 1);
    assert(return_assignement_player_objet(board, 0, 0, 0, POTION) == 0);
    assert(return_assignement_player_objet(board, 0, 0, 0, MONTURE) == 1);
}

void test_manage_turn_expiration(struct player** players) {
    initialize_quests(0);
    struct quest_board* board = generate_quest_board();
    fill_quest_board(board, 0);

    for (int turn = 1; turn < BOARD_MAX_TIME; turn++) {
        manage_turn(board, players);
        fill_quest_board(board, 10);
        assert(quest_is_valid(return_quest(board, 0)) == 1);
        assert(quest_level(return_quest(board, 0)) == 0);
    }

    manage_turn(board, players);
    assert(quest_is_valid(return_quest(board, 0)) == 1);
    fill_quest_board(board, 10);
    assert(quest_is_valid(return_quest(board, 0)) == 1);
    assert(quest_level(return_quest(board, 0)) == 10);
}

void test_manage_turn_completion_and_rewards(struct player** players) {
    initialize_quests(0);
    struct quest_board* board = generate_quest_board();
    fill_quest_board(board, 0);

    struct knight* kn = player_knight(players, 0, 0);
    unsigned int initial_score = score_player(players, 0);
    unsigned int initial_lvl = knight_lvl(kn);

    start_quest_on_board(board, 0, 2);
    set_quest_winner(board, 0, 0, 17);
    assignement_player_knight(board, 0, 0, 0, 0);

    manage_turn(board, players);
    assert(quest_in_progress(board, 0) == 1);
    assert(quest_remaining_duration(board, 0) == 1);
    assert(score_player(players, 0) == initial_score);

    manage_turn(board, players);
    assert(quest_in_progress(board, 0) == 0);
    assert(quest_is_valid(return_quest(board, 0)) == 0);
    assert(quest_is_winner(board, 0, 0) == 0);
    assert(score_player(players, 0) == initial_score + 17);
    assert(knight_lvl(kn) == initial_lvl + 1);

    fill_quest_board(board, 5);
    assert(quest_is_valid(return_quest(board, 0)) == 1);
    assert(quest_level(return_quest(board, 0)) == 5);

    unsigned int score_before_d1 = score_player(players, 0);
    start_quest_on_board(board, 1, 1);
    set_quest_winner(board, 1, 0, 9);
    assignement_player_knight(board, 0, 1, 0, 0);

    manage_turn(board, players);
    assert(quest_in_progress(board, 1) == 0);
    assert(quest_is_valid(return_quest(board, 1)) == 0);
    assert(score_player(players, 0) == score_before_d1 + 9);
}

int main(void) {
    srand(42);
    struct player** players = init_players();
    add_knight_to_player_if_needed(players, 1);

    test_generate_and_fill_board();
    test_setters_and_getters();
    test_manage_turn_expiration(players);
    test_manage_turn_completion_and_rewards(players);

    printf("Tous les tests quest_panel.c sont passés avec succès !\n");
    return 0;
}