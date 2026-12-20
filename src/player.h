#ifndef __EXALTEGRAAL_PLAYER_H__
#define __EXALTEGRAAL_PLAYER_H__

#include "knights.h"
#include "objet.h"
#include "quest.h"
#include "score.h"

/** Number of players competing in a game. */
#ifndef NUM_PLAYERS
#define NUM_PLAYERS 2
#endif

/** Maximum number of knights and objets of each type per player. */
#ifndef PLAYER_MAX_ENTITIES
#define PLAYER_MAX_ENTITIES 2
#endif

/** Maximum level difference allowed above a quest's level for eligibility. */
#ifndef QUEST_MAX_DIFF_ELIGIBILITY
#define QUEST_MAX_DIFF_ELIGIBILITY 5
#endif

/** Buffer size allocated for each player's name. */
#ifndef PLAYER_NAME_LEN
#define PLAYER_NAME_LEN 32
#endif

/** Abstract structs representing a quest board and a player. */
struct quest_board;
struct player;

/** Initializes and returns the array of players. */
struct player** init_players(void);

/** Adds one knight and one objet per type to each player if a slot is empty,
 *  scaled to current_turn. */
void add_knight_to_player_if_needed(struct player** players, int current_turn);

/** Computes the quest difficulty threshold for the current turn. */
unsigned int compute_turn_difficulty(struct player** players);

/** Assigns available knights and objets from players to quests on board. */
void affectations(struct player** players, struct quest_board* board);

/** Displays all players, their scores, knights and objets on stdout. */
void print_players(struct player** players);

/** Displays the active quest affectations on stdout. */
void print_affectations(struct player** players,
                        const struct quest_board* board);

/** Displays a compact summary of current_turn on stdout. */
void print_turn_null(struct player** players,
                     const struct quest_board* board,
                     int current_turn);

/** Displays the final scores and winner(s) on stdout. */
void print_end_game(struct player** players, int verbose);

/** Returns the remaining busy turns for knight k of player p. */
int player_entitie_occuped(struct player** players, int p, int k);

/** Decrements the remaining busy turns for knight k of player p. */
void dec_entitie_occuped(struct player** players, int p, int k);

/** Returns the remaining busy turns for objet o of type for player p. */
int player_objet_occuped(struct player** players, int p, int type, int o);

/** Decrements the remaining busy turns for objet o of type for player p. */
void dec_objet_occuped(struct player** players, int p, int type, int o);

/** Adds score points to player p. */
void add_score_player(struct player** players, int p, int score);

/** Returns knight k belonging to player p. */
struct knight* player_knight(struct player** players, int p, int k);

/** Returns the name of player p. */
char* name_player(struct player** players, int p);

/** Returns the current score of player p. */
unsigned int score_player(struct player** players, int p);

#endif  // __EXALTEGRAAL_PLAYER_H__