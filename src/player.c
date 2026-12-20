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
        snprintf(players_storage[i].name, sizeof(players_storage[i].name),
                 "Player %d", i + 1);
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
                players[p]->knights_player[i] = knight_generate(current_turn);
                break;
            }
        }
        for (int t = 0; t < OBJET_TYPE_COUNT; t++) {
            for (int i = 0; i < PLAYER_MAX_ENTITIES; i++) {
                if (!objet_is_valid(players[p]->objets_player[t][i])) {
                    players[p]->objets_player[t][i] = objet_generate((enum objet_type)t,
                                                                     current_turn);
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

static void equip_knight_randomly(struct player *pl, struct knight *kn,
                                  int proposed_obj[OBJET_TYPE_COUNT][PLAYER_MAX_ENTITIES],
                                  int chosen[OBJET_TYPE_COUNT],
                                  unsigned int max_lvl) {
    knight_unequip_all(kn);
    for (int t = 0; t < OBJET_TYPE_COUNT; t++) {
        chosen[t] = -1;
        if (rand() % 2 != 1) {
            continue;
        }
        for (int o = 0; o < PLAYER_MAX_ENTITIES; o++) {
            if (!objet_is_valid(pl->objets_player[t][o]) ||
                pl->objet_occuped[t][o] != 0 || proposed_obj[t][o]) {
                continue;
            }
            knight_equip_objet(kn, (enum objet_type)t, pl->objets_player[t][o]);
            if (knight_lvl(kn) <= max_lvl) {
                chosen[t] = o;
                break;
            }
            knight_equip_objet(kn, (enum objet_type)t, NULL);
        }
    }
}

static unsigned int compute_effective_duration(
    struct player **players, const struct quest_t *q,
    const unsigned int scores[NUM_PLAYERS], unsigned int best_score,
    int chosen_obj[NUM_PLAYERS][BOARD_MAX_QUESTS][QUEST_MAX_SLOTS][OBJET_TYPE_COUNT],
    int q_idx) {
    unsigned int dur = quest_duration(q);
    unsigned int slots = quest_slots(q);
    unsigned int min_red = 0;
    int first = 1;

    for (int p = 0; p < NUM_PLAYERS; p++) {
        if (scores[p] != best_score || slots == 0) {
            continue;
        }
        for (unsigned int s = 0; s < slots; s++) {
            int m_id = chosen_obj[p][q_idx][s][MONTURE];
            unsigned int red = (m_id >= 0)
                                   ? objet_turn_reduction(players[p]->objets_player[MONTURE][m_id])
                                   : 0;
            if (first || red < min_red) {
                min_red = red;
                first = 0;
            }
        }
    }
    return (dur > min_red) ? (dur - min_red) : 1;
}

static void apply_quest_winners(
    struct player **players, struct quest_board *board, int q_idx,
    unsigned int slots, unsigned int eff_dur,
    const unsigned int scores[NUM_PLAYERS], unsigned int best_score,
    int chosen_obj[NUM_PLAYERS][BOARD_MAX_QUESTS][QUEST_MAX_SLOTS][OBJET_TYPE_COUNT]) {
    start_quest_on_board(board, q_idx, eff_dur);

    for (int p = 0; p < NUM_PLAYERS; p++) {
        if (scores[p] != best_score) {
            continue;
        }
        set_quest_winner(board, q_idx, p, best_score);
        for (unsigned int s = 0; s < slots; s++) {
            int k_id = return_assignement_player_knight(board, p, q_idx, s);
            players[p]->occuped[k_id] = eff_dur;

            for (int t = 0; t < OBJET_TYPE_COUNT; t++) {
                int o_id = chosen_obj[p][q_idx][s][t];
                if (o_id >= 0) {
                    players[p]->objet_occuped[t][o_id] = eff_dur;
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

    int tmp_knights[QUEST_MAX_SLOTS];
    int tmp_obj[QUEST_MAX_SLOTS][OBJET_TYPE_COUNT];
    int local_proposed_obj[OBJET_TYPE_COUNT][PLAYER_MAX_ENTITIES];

    for (int t = 0; t < OBJET_TYPE_COUNT; t++) {
        for (int o = 0; o < PLAYER_MAX_ENTITIES; o++) {
            local_proposed_obj[t][o] = proposed_obj[t][o];
        }
    }

    for (int k = 0; k < PLAYER_MAX_ENTITIES && count < slots; k++) {
        struct knight *kn = pl->knights_player[k];
        if (!knight_is_valid(kn) || pl->occuped[k] != 0 || proposed[k] ||
            knight_lvl(kn) > max_lvl) {
            continue;
        }
        tmp_knights[count] = k;
        equip_knight_randomly(pl, kn, local_proposed_obj, tmp_obj[count], max_lvl);
        for (int t = 0; t < OBJET_TYPE_COUNT; t++) {
            if (tmp_obj[count][t] >= 0) {
                local_proposed_obj[t][tmp_obj[count][t]] = 1;
            }
        }
        score += valid_quest(kn, q);
        knight_unequip_all(kn);
        count++;
    }

    if (count < slots) {
        return 0;
    }

    for (unsigned int s = 0; s < slots; s++) {
        proposed[tmp_knights[s]] = 1;
        assignement_player_knight(board, p, q_idx, s, tmp_knights[s]);
        for (int t = 0; t < OBJET_TYPE_COUNT; t++) {
            int o = tmp_obj[s][t];
            chosen_obj[s][t] = o;
            assignement_player_objet(board, p, q_idx, s, t, o);
            if (o >= 0) {
                proposed_obj[t][o] = 1;
            }
        }
    }
    return score;
}

void affectations(struct player **players, struct quest_board *board) {
    int proposed[NUM_PLAYERS][PLAYER_MAX_ENTITIES] = {0};
    int proposed_obj[NUM_PLAYERS][OBJET_TYPE_COUNT][PLAYER_MAX_ENTITIES] = {0};
    int chosen_obj[NUM_PLAYERS][BOARD_MAX_QUESTS][QUEST_MAX_SLOTS][OBJET_TYPE_COUNT] = {0};

    for (int q_idx = 0; q_idx < BOARD_MAX_QUESTS; q_idx++) {
        struct quest_t *q = return_quest(board, q_idx);
        unsigned int slots = quest_slots(q);

        if (!quest_is_valid(q) || quest_in_progress(board, q_idx) ||
            slots == 0 || slots > QUEST_MAX_SLOTS) {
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
            unsigned int eff_dur = compute_effective_duration(players, q, scores, best_score,
                                                              chosen_obj, q_idx);
            apply_quest_winners(players, board, q_idx, slots, eff_dur,
                                scores, best_score, chosen_obj);
        }
    }
}

static void print_availability(unsigned int turns) {
    if (turns == 0) {
        printf("  [Disponible]           ");
    } else {
        printf("  [Occupé : %u tour(s)]  ", turns);
    }
}

static void print_winners(struct player **players, unsigned int max_score) {
    int first = 1;
    for (int p = 0; p < NUM_PLAYERS; p++) {
        if (players[p]->score == max_score) {
            if (!first) {
                printf(", ");
            }
            printf("%s", players[p]->name);
            first = 0;
        }
    }
}

void print_players(struct player **players) {
    const char *type_names[OBJET_TYPE_COUNT] = {"Armes", "Potions", "Montures"};
    for (int p = 0; p < NUM_PLAYERS; p++) {
        printf("=== %s (Score : %u) ===\nKnights :\n", players[p]->name, players[p]->score);
        for (int k = 0; k < PLAYER_MAX_ENTITIES; k++) {
            if (knight_is_valid(players[p]->knights_player[k])) {
                print_availability(players[p]->occuped[k]);
                knight_print(players[p]->knights_player[k]);
            }
        }
        for (int t = 0; t < OBJET_TYPE_COUNT; t++) {
            printf("%s :\n", type_names[t]);
            for (int o = 0; o < PLAYER_MAX_ENTITIES; o++) {
                if (objet_is_valid(players[p]->objets_player[t][o])) {
                    print_availability(players[p]->objet_occuped[t][o]);
                    objet_print(players[p]->objets_player[t][o]);
                }
            }
        }
    }
}

static unsigned int compute_equipped_level(const struct player *pl,
                                           const struct quest_board *board,
                                           int q_idx, int p, int slot,
                                           const struct knight *kn) {
    unsigned int eq_lvl = 0;
    for (int st_idx = 0; st_idx < STAT_COUNT; st_idx++) {
        unsigned int val = knight_stat(kn, (enum stat_t)st_idx);
        for (int t = 0; t < OBJET_TYPE_COUNT; t++) {
            int o = return_assignement_player_objet(board, p, q_idx, slot, t);
            if (o >= 0 && o < PLAYER_MAX_ENTITIES && objet_is_valid(pl->objets_player[t][o])) {
                val += objet_stat(pl->objets_player[t][o], (enum stat_t)st_idx);
            }
        }
        if (val > STAT_MAX_VALUE) {
            val = STAT_MAX_VALUE;
        }
        eq_lvl += val;
    }
    return eq_lvl;
}

static void print_slot_objets(const struct player *pl, const struct quest_board *board,
                              int q_idx, int p, int slot) {
    const char *type_labels[OBJET_TYPE_COUNT] = {"Arme", "Potion", "Monture"};
    int first = 1;

    printf(" [");
    for (int t = 0; t < OBJET_TYPE_COUNT; t++) {
        int o = return_assignement_player_objet(board, p, q_idx, slot, t);
        if (o < 0 || o >= PLAYER_MAX_ENTITIES || !objet_is_valid(pl->objets_player[t][o])) {
            continue;
        }
        const struct objet *obj = pl->objets_player[t][o];
        if (!first) {
            printf(", ");
        }
        if (t == MONTURE) {
            printf("%s: %s (Niv %u, Réd %u)", type_labels[t], objet_name(obj),
                   objet_lvl(obj), objet_turn_reduction(obj));
        } else {
            printf("%s: %s (Niv %u)", type_labels[t], objet_name(obj), objet_lvl(obj));
        }
        first = 0;
    }
    if (first) {
        printf("aucun objet");
    }
    printf("]");
}

void print_affectations(struct player **players, const struct quest_board *board) {
    int found = 0;
    for (int i = 0; i < BOARD_MAX_QUESTS; i++) {
        if (!quest_in_progress(board, i)) {
            continue;
        }

        const struct quest_t *q = return_quest(board, i);
        unsigned int q_lvl = quest_level(q);
        unsigned int q_dur = quest_duration(q);
        unsigned int max_elig = q_lvl + QUEST_MAX_DIFF_ELIGIBILITY;

        for (int p = 0; p < NUM_PLAYERS; p++) {
            if (!quest_is_winner(board, i, p)) {
                continue;
            }
            found = 1;
            printf("%s : \"%s\" (niv %u, élig <= %u | score : %u | durée restante : %u, base : %u)\n",
                   players[p]->name,
                   quest_name(q),
                   q_lvl,
                   max_elig,
                   quest_winner_score(board, i, p),
                   quest_remaining_duration(board, i),
                   q_dur);

            for (int s = 0; s < QUEST_MAX_SLOTS; s++) {
                int k = return_assignement_player_knight(board, p, i, s);
                if (k < 0 || k >= PLAYER_MAX_ENTITIES ||
                    !knight_is_valid(players[p]->knights_player[k])) {
                    continue;
                }
                const struct knight *kn = players[p]->knights_player[k];
                unsigned int eq_lvl = compute_equipped_level(players[p], board, i, p, s, kn);
                printf("  -> %s (niv base %u, équipé %u)",
                       knight_name(kn), knight_lvl(kn), eq_lvl);
                print_slot_objets(players[p], board, i, p, s);
                printf("\n");
            }
        }
    }
    if (!found) {
        printf("Aucune affectation en cours.\n");
    }
}

void print_turn_null(struct player **players, const struct quest_board *board, int current_turn) {
    printf("[T%d]", current_turn);
    for (int p = 0; p < NUM_PLAYERS; p++) {
        printf(" P%d:%u", p + 1, players[p]->score);
    }
    printf(" |");

    int found = 0;
    for (int i = 0; i < BOARD_MAX_QUESTS; i++) {
        if (!quest_in_progress(board, i)) {
            continue;
        }
        const struct quest_t *q = return_quest(board, i);
        for (int p = 0; p < NUM_PLAYERS; p++) {
            if (!quest_is_winner(board, i, p)) {
                continue;
            }
            found = 1;
            printf(" P%d->\"%s\"(+%u,%ut)",
                   p + 1,
                   quest_name(q),
                   quest_winner_score(board, i, p),
                   quest_remaining_duration(board, i));
        }
    }
    if (!found) {
        printf(" aucune");
    }
    printf("\n");
}

void print_end_game(struct player **players, int verbose) {
    unsigned int max_score = 0;
    int winner_count = 0;

    for (int p = 0; p < NUM_PLAYERS; p++) {
        unsigned int sc = players[p]->score;
        if (p == 0 || sc > max_score) {
            max_score = sc;
            winner_count = 1;
        } else if (sc == max_score) {
            winner_count++;
        }
    }

    if (!verbose) {
        printf("FIN |");
        for (int p = 0; p < NUM_PLAYERS; p++) {
            printf(" P%d:%u", p + 1, players[p]->score);
        }
        printf(" | %s : ", (winner_count > 1) ? "Égalité" : "Vainqueur");
        print_winners(players, max_score);
        printf(" (%u pts)\n", max_score);
        return;
    }

    printf("##################### Fin de la partie #####################\n");
    printf("Scores finaux :\n");
    for (int p = 0; p < NUM_PLAYERS; p++) {
        printf("  %s : %u point(s)\n", players[p]->name, players[p]->score);
    }
    printf("%s : ", (winner_count > 1) ? "Égalité entre" : "Vainqueur");
    print_winners(players, max_score);
    printf(" (%u point(s))\n", max_score);
}