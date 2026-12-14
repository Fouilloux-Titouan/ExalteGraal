#ifndef PLAYER_H
#define PLAYER_H

#include "knights.h"
#include "objet.h"
#include "quest.h"
#include "score.h"

#define NUM_PLAYERS 2
#define PLAYER_MAX_ENTITIES 2
#define QUEST_MAX_DIFF_ELIGIBILITY 5
#define PLAYER_NAME_LEN 32

struct quest_board;
struct player;

// Init list of players
struct player **init_players(void);

// Add knight and objets to player
void add_knight_to_player_if_needed(struct player **players, int current_turn);

// Calculate the turn difficulty
unsigned int compute_turn_difficulty(struct player **players);

// Print players
void print_players(struct player **players);

// Affect knights to quests
void affectations(struct player **players, struct quest_board *board);

// Print affectations
void print_affectations(struct player **players, const struct quest_board *board);

// Getters & Setters
int player_entitie_occuped(struct player **players, int p, int k);
void dec_entitie_occuped(struct player **players, int p, int k);
int player_objet_occuped(struct player **players, int p, int type, int o);
void dec_objet_occuped(struct player **players, int p, int type, int o);
void add_score_player(struct player **players, int p, int score);
struct knight *player_knight(struct player **players, int p, int k);
char *name_player(struct player **players, int p);
unsigned int score_player(struct player **players, int p);

#endif // PLAYER_H