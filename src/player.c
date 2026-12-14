#include <stdio.h>
#include <stdlib.h>

#include "knights.h"
#include "objet.h"
#include "player.h"
#include "quest_panel.h"

struct player {
    char name[PLAYER_NAME_LEN];
    unsigned int score;
    struct knight *knights_player[PLAYER_MAX_ENTITIES];
    unsigned int occuped[PLAYER_MAX_ENTITIES];
    struct objet *objets_player[OBJET_TYPE_COUNT][PLAYER_MAX_ENTITIES];
    unsigned int objet_occuped[OBJET_TYPE_COUNT][PLAYER_MAX_ENTITIES];
};

static struct player players_storage[NUM_PLAYERS];
static struct player *players_ptr[NUM_PLAYERS];


int player_entitie_occuped(struct player **players, int p, int k) {
    return players[p]->occuped[k];
}

void dec_entitie_occuped(struct player **players, int p, int k) {
    if (players[p]->occuped[k] > 0) {
        players[p]->occuped[k]--;
    }
}

int player_objet_occuped(struct player **players, int p, int type, int o) {
    return players[p]->objet_occuped[type][o];
}

void dec_objet_occuped(struct player **players, int p, int type, int o) {
    if (players[p]->objet_occuped[type][o] > 0) {
        players[p]->objet_occuped[type][o]--;
    }
}

void add_score_player(struct player **players, int p, int score) {
    players[p]->score += score;
}

struct knight *player_knight(struct player **players, int p, int k) {
    return players[p]->knights_player[k];
}

char *name_player(struct player **players, int p) {
    return players[p]->name;
}

unsigned int score_player(struct player **players, int p) {
    return players[p]->score;
}

struct player **init_players(void) {
    for (int i = 0; i < NUM_PLAYERS; i++) {
        snprintf(players_storage[i].name, sizeof(players_storage[i].name), "Player %d", i + 1);
        players_storage[i].score = 0;

        for (int a = 0; a < PLAYER_MAX_ENTITIES; a++) {
            players_storage[i].knights_player[a] = knight_generate_invalid();
            players_storage[i].occuped[a] = 0;
        }
        for (int t = 0; t < OBJET_TYPE_COUNT; t++) {
            for (int a = 0; a < PLAYER_MAX_ENTITIES; a++) {
                players_storage[i].objets_player[t][a] = objet_generate_invalid();
                players_storage[i].objet_occuped[t][a] = 0;
            }
        }
        players_ptr[i] = &players_storage[i];
    }
    return players_ptr;
}

void add_knight_to_player_if_needed(struct player **players, int current_turn) {
    for (int p = 0; p < NUM_PLAYERS; p++) {
        for (int i = 0; i < PLAYER_MAX_ENTITIES; i++) {
            if (!knight_is_valid(players[p]->knights_player[i])) {
                struct knight *k = knight_generate(current_turn);
                knight_set_used(k, 1);
                players[p]->knights_player[i] = k;
                break;
            }
        }
        for (int t = 0; t < OBJET_TYPE_COUNT; t++) {
            for (int i = 0; i < PLAYER_MAX_ENTITIES; i++) {
                if (!objet_is_valid(players[p]->objets_player[t][i])) {
                    players[p]->objets_player[t][i] = objet_generate((enum objet_type)t, current_turn);
                    break;
                }
            }
        }
    }
}

unsigned int compute_turn_difficulty(struct player **players) {
    int min_player_level = STAT_COUNT * STAT_MAX_VALUE;

    for (int p = 0; p < NUM_PLAYERS; p++) {
        int count = 0;
        int sum_levels = 0;
        for (int k = 0; k < PLAYER_MAX_ENTITIES; k++) {
            if (knight_is_valid(players[p]->knights_player[k])) {
                sum_levels += knight_lvl(players[p]->knights_player[k]);
                count++;
            }
        }
        int player_level = (count > 0) ? (sum_levels / count) : 0;
        if (player_level < min_player_level) {
            min_player_level = player_level;
        }
    }
    return 5 * (min_player_level / 5);
}


void print_players(struct player **players) {
    const char *type_names[OBJET_TYPE_COUNT] = {"Armes", "Potions", "Montures"};
    for (int p = 0; p < NUM_PLAYERS; p++) {
        printf("Player name : %s (Score : %u)\nKnights :\n", players[p]->name, players[p]->score);
        for (int k = 0; k < PLAYER_MAX_ENTITIES; k++) {
            if (knight_is_valid(players[p]->knights_player[k])) {
                printf("  [Disponible dans %u tour(s)] ", players[p]->occuped[k]);
                knight_print(players[p]->knights_player[k]);
            }
        }
        for (int t = 0; t < OBJET_TYPE_COUNT; t++) {
            printf("%s :\n", type_names[t]);
            for (int o = 0; o < PLAYER_MAX_ENTITIES; o++) {
                if (objet_is_valid(players[p]->objets_player[t][o])) {
                    printf("  [Disponible dans %u tour(s)] ", players[p]->objet_occuped[t][o]);
                    objet_print(players[p]->objets_player[t][o]);
                }
            }
        }
    }
}


static void equip_knight_randomly(struct player *pl, struct knight *kn,
                                  int proposed_obj[OBJET_TYPE_COUNT][PLAYER_MAX_ENTITIES],
                                  int chosen[OBJET_TYPE_COUNT]) {
    knight_unequip_all(kn);
    for (int t = 0; t < OBJET_TYPE_COUNT; t++) {
        chosen[t] = -1;
        if (rand() % 2 == 1) {
            for (int o = 0; o < PLAYER_MAX_ENTITIES; o++) {
                if (objet_is_valid(pl->objets_player[t][o]) &&
                    pl->objet_occuped[t][o] == 0 && !proposed_obj[t][o]) {
                    chosen[t] = o;
                    knight_equip_objet(kn, (enum objet_type)t, pl->objets_player[t][o]);
                    break;
                }
            }
        }
    }
}

static unsigned int propose_for_player(struct player *pl, int p, struct quest_board *board,
                                       int q_idx, const struct quest_t *q,
                                       int proposed[PLAYER_MAX_ENTITIES],
                                       int proposed_obj[OBJET_TYPE_COUNT][PLAYER_MAX_ENTITIES],
                                       int chosen_obj[QUEST_MAX_SLOTS][OBJET_TYPE_COUNT]) {
    unsigned int slots = quest_slots(q);
    unsigned int max_lvl = quest_level(q) + QUEST_MAX_DIFF_ELIGIBILITY;
    unsigned int count = 0;
    unsigned int score = 0;

    for (int k = 0; k < PLAYER_MAX_ENTITIES && count < slots; k++) {
        struct knight *kn = pl->knights_player[k];
        if (knight_is_valid(kn) && pl->occuped[k] == 0 && !proposed[k] && knight_lvl(kn) <= max_lvl) {
            assignement_player_knight(board, p, q_idx, count, k);
            equip_knight_randomly(pl, kn, proposed_obj, chosen_obj[count]);
            score += valid_quest(kn, q);
            knight_unequip_all(kn);
            count++;
        }
    }

    if (count < slots) {
        return 0;
    }

    for (unsigned int s = 0; s < slots; s++) {
        proposed[return_assignement_player_knight(board, p, q_idx, s)] = 1;
        for (int t = 0; t < OBJET_TYPE_COUNT; t++) {
            if (chosen_obj[s][t] >= 0) {
                proposed_obj[t][chosen_obj[s][t]] = 1;
            }
        }
    }
    return score;
}

static unsigned int compute_effective_duration(struct player **players, const struct quest_t *q,
                                               const unsigned int scores[NUM_PLAYERS], unsigned int best_score,
                                               int chosen_obj[NUM_PLAYERS][BOARD_MAX_QUESTS][QUEST_MAX_SLOTS][OBJET_TYPE_COUNT],
                                               int q_idx) {
    unsigned int dur = quest_duration(q);
    unsigned int eff_dur = dur;
    unsigned int slots = quest_slots(q);

    for (int p = 0; p < NUM_PLAYERS; p++) {
        if (scores[p] == best_score) {
            for (unsigned int s = 0; s < slots; s++) {
                int m_id = chosen_obj[p][q_idx][s][MONTURE];
                unsigned int red = (m_id >= 0) ? objet_turn_reduction(players[p]->objets_player[MONTURE][m_id]) : 0;
                unsigned int candidate = (dur > red) ? (dur - red) : 1;
                if (candidate < eff_dur) {
                    eff_dur = candidate;
                }
            }
        }
    }
    return eff_dur;
}

static void apply_quest_winners(struct player **players, struct quest_board *board, int q_idx,
                                unsigned int slots, unsigned int eff_dur,
                                const unsigned int scores[NUM_PLAYERS], unsigned int best_score,
                                int chosen_obj[NUM_PLAYERS][BOARD_MAX_QUESTS][QUEST_MAX_SLOTS][OBJET_TYPE_COUNT]) {
    start_quest_on_board(board, q_idx, eff_dur + 1);

    for (int p = 0; p < NUM_PLAYERS; p++) {
        if (scores[p] == best_score) {
            set_quest_winner(board, q_idx, p, best_score);
            for (unsigned int s = 0; s < slots; s++) {
                int k_id = return_assignement_player_knight(board, p, q_idx, s);
                players[p]->occuped[k_id] = eff_dur + 1;

                for (int t = 0; t < OBJET_TYPE_COUNT; t++) {
                    int o_id = chosen_obj[p][q_idx][s][t];
                    if (o_id >= 0) {
                        players[p]->objet_occuped[t][o_id] = eff_dur + 1;
                    }
                }
            }
        }
    }
}

void affectations(struct player **players, struct quest_board *board) {
    int proposed[NUM_PLAYERS][PLAYER_MAX_ENTITIES] = {0};
    int proposed_obj[NUM_PLAYERS][OBJET_TYPE_COUNT][PLAYER_MAX_ENTITIES] = {0};
    int chosen_obj[NUM_PLAYERS][BOARD_MAX_QUESTS][QUEST_MAX_SLOTS][OBJET_TYPE_COUNT];

    for (int q_idx = 0; q_idx < BOARD_MAX_QUESTS; q_idx++) {
        struct quest_t *q = return_quest(board, q_idx);
        unsigned int slots = quest_slots(q);

        if (!quest_is_valid(q) || quest_in_progress(board, q_idx) || slots == 0 || slots > QUEST_MAX_SLOTS) {
            continue;
        }

        unsigned int scores[NUM_PLAYERS] = {0};
        unsigned int best_score = 0;

        for (int p = 0; p < NUM_PLAYERS; p++) {
            scores[p] = propose_for_player(players[p], p, board, q_idx, q,
                                           proposed[p], proposed_obj[p], chosen_obj[p][q_idx]);
            if (scores[p] > best_score) {
                best_score = scores[p];
            }
        }

        if (best_score > 0) {
            unsigned int eff_dur = compute_effective_duration(players, q, scores, best_score, chosen_obj, q_idx);
            apply_quest_winners(players, board, q_idx, slots, eff_dur, scores, best_score, chosen_obj);
        }
    }
}

void print_affectations(struct player **players, const struct quest_board *board) {
    for (int i = 0; i < BOARD_MAX_QUESTS; i++) {
        if (!quest_in_progress(board, i)) {
            continue;
        }

        const struct quest_t *q = return_quest(board, i);
        for (int p = 0; p < NUM_PLAYERS; p++) {
            if (!quest_is_winner(board, i, p)) {
                continue;
            }
            printf("%s : \"%s\" (score : %u, durée restante : %u)",
                   players[p]->name,
                   quest_name(q),
                   quest_winner_score(board, i, p),
                   quest_remaining_duration(board, i) - 1);
            for (int s = 0; s < QUEST_MAX_SLOTS; s++) {
                int k = return_assignement_player_knight(board, p, i, s);
                if (k >= 0) {
                    printf(" | envoie : %s", knight_name(players[p]->knights_player[k]));
                }
            }
            printf("\n");
        }
    }
}