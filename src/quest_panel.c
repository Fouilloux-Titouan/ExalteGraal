#include <stdio.h>

#include "quest_panel.h"
#include "player.h"
#include "quest.h"

struct quest_board {
    struct quest_t *list_of_quests[BOARD_MAX_QUESTS];
    unsigned int remaining_duration[BOARD_MAX_QUESTS];
    unsigned int in_progress[BOARD_MAX_QUESTS];
    unsigned int completed[BOARD_MAX_QUESTS];
    unsigned int reset[BOARD_MAX_QUESTS];

    int winner[BOARD_MAX_QUESTS][NUM_PLAYERS];
    unsigned int winner_score[BOARD_MAX_QUESTS][NUM_PLAYERS];
    int assigned_knights[BOARD_MAX_QUESTS][NUM_PLAYERS][QUEST_MAX_SLOTS];
    int assigned_objets[BOARD_MAX_QUESTS][NUM_PLAYERS][QUEST_MAX_SLOTS][OBJET_TYPE_COUNT];
};

static void reset_board_slot(struct quest_board *qb, int i) {
    qb->list_of_quests[i] = generate_invalid_quest();
    qb->remaining_duration[i] = 0;
    qb->in_progress[i] = 0;
    qb->completed[i] = 0;
    qb->reset[i] = 0;
    for (int p = 0; p < NUM_PLAYERS; p++) {
        qb->winner[i][p] = 0;
        qb->winner_score[i][p] = 0;
        for (int s = 0; s < QUEST_MAX_SLOTS; s++) {
            qb->assigned_knights[i][p][s] = -1;
            for (int t = 0; t < OBJET_TYPE_COUNT; t++) {
                qb->assigned_objets[i][p][s][t] = -1;
            }
        }
    }
}

struct quest_board *generate_quest_board(void) {
    static struct quest_board quest_board;

    for (int i = 0; i < BOARD_MAX_QUESTS; i++) {
        reset_board_slot(&quest_board, i);
    }
    return &quest_board;
}

void fill_quest_board(struct quest_board *quest_board, unsigned int turn_difficulty) {
    for (int i = 0; i < BOARD_MAX_QUESTS; i++) {
        struct quest_t *q = quest_board->list_of_quests[i];
        int expired = (!quest_board->in_progress[i] && quest_board->reset[i] >= BOARD_MAX_TIME);

        if (!quest_is_valid(q) || quest_board->completed[i] || expired) {
            quest_complete(q);
            reset_board_slot(quest_board, i);
            struct quest_t *new_q = generate_random_quest(QUEST_MAX_DURATION, QUEST_MAX_SLOTS,
                                                          turn_difficulty);
            quest_board->list_of_quests[i] = new_q;
            quest_board->remaining_duration[i] = quest_duration(new_q);
        }
    }
}

void manage_turn(struct quest_board *qb, struct player **players) {
    for (int p = 0; p < NUM_PLAYERS; p++) {
        for (int k = 0; k < PLAYER_MAX_ENTITIES; k++) {
            dec_entitie_occuped(players, p, k);
        }
        for (int t = 0; t < OBJET_TYPE_COUNT; t++) {
            for (int o = 0; o < PLAYER_MAX_ENTITIES; o++) {
                dec_objet_occuped(players, p, t, o);
            }
        }
    }

    for (int i = 0; i < BOARD_MAX_QUESTS; i++) {
        struct quest_t *q = qb->list_of_quests[i];
        if (!quest_is_valid(q) || qb->completed[i]) {
            continue;
        }
        if (!qb->in_progress[i]) {
            qb->reset[i]++;
            continue;
        }
        if (qb->remaining_duration[i] > 0 && --qb->remaining_duration[i] > 0) {
            continue;
        }

        int slots = (int)quest_slots(q);
        for (int p = 0; p < NUM_PLAYERS; p++) {
            if (!qb->winner[i][p]) {
                continue;
            }
            add_score_player(players, p, qb->winner_score[i][p]);
            for (int s = 0; s < slots; s++) {
                int k_id = qb->assigned_knights[i][p][s];
                if (k_id >= 0 && k_id < PLAYER_MAX_ENTITIES) {
                    knight_improve(player_knight(players, p, k_id));
                }
            }
            qb->winner[i][p] = 0;
        }
        quest_complete(q);
        qb->in_progress[i] = 0;
        qb->completed[i] = 1;
    }
}

struct quest_t *return_quest(const struct quest_board *board, int q) {
    return board->list_of_quests[q];
}

unsigned int quest_in_progress(const struct quest_board *board, int q) {
    return board->in_progress[q];
}

unsigned int quest_remaining_duration(const struct quest_board *board, int q) {
    return board->remaining_duration[q];
}

int quest_is_winner(const struct quest_board *board, int q, int p) {
    return board->winner[q][p];
}

unsigned int quest_winner_score(const struct quest_board *board, int q, int p) {
    return board->winner_score[q][p];
}

void start_quest_on_board(struct quest_board *board, int q, unsigned int duration) {
    board->in_progress[q] = 1;
    board->remaining_duration[q] = duration;
}

void set_quest_winner(struct quest_board *board, int q, int p, unsigned int score) {
    board->winner[q][p] = 1;
    board->winner_score[q][p] = score;
}

void assignement_player_knight(struct quest_board *board, int p, int q, int count, int k) {
    board->assigned_knights[q][p][count] = k;
}

int return_assignement_player_knight(const struct quest_board *board, int p, int q, int s) {
    return board->assigned_knights[q][p][s];
}

void assignement_player_objet(struct quest_board *board, int p, int q, int slot, int type, int obj_idx) {
    board->assigned_objets[q][p][slot][type] = obj_idx;
}

int return_assignement_player_objet(const struct quest_board *board, int p, int q, int slot, int type) {
    return board->assigned_objets[q][p][slot][type];
}

void print_quest_board(const struct quest_board *quest_board) {
    for (int i = 0; i < BOARD_MAX_QUESTS; i++) {
        const struct quest_t *q = quest_board->list_of_quests[i];
        printf("[%d] ", i + 1);
        if (!quest_is_valid(q)) {
            printf("[Invalide] ");
        } else if (quest_board->completed[i]) {
            printf("[Terminée] ");
        } else if (quest_board->in_progress[i]) {
            printf("[En cours : %u/%u t] ",
                   quest_board->remaining_duration[i], quest_duration(q));
        } else {
            printf("[Libre, attente : %u/%d t] ",
                   quest_board->reset[i], BOARD_MAX_TIME);
        }
        quest_print(q);
    }
}