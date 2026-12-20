#ifndef __EXALTEGRAAL_QUEST_PANEL_H__
#define __EXALTEGRAAL_QUEST_PANEL_H__

#include "player.h"

/** Maximum number of quests simultaneously held on the board. */
#ifndef BOARD_MAX_QUESTS
#define BOARD_MAX_QUESTS (2 * NUM_PLAYERS)
#endif

/** Maximum number of idle turns before an unassigned quest is replaced. */
#ifndef BOARD_MAX_TIME
#define BOARD_MAX_TIME 3
#endif

/** Abstract struct representing the quest board. */
struct quest_board;

/** Creates and returns a quest board filled with invalid quests. */
struct quest_board* generate_quest_board(void);

/** Refills invalid, completed or expired slots on quest_board with random
 *  quests matching turn_difficulty. */
void fill_quest_board(struct quest_board* quest_board,
                      unsigned int turn_difficulty);

/** Updates occupancy counters, idle timers and completed quests at the start
 *  of a turn. */
void manage_turn(struct quest_board* quest_board, struct player** players);

/** Displays all quests currently on quest_board on stdout. */
void print_quest_board(const struct quest_board* quest_board);

/** Returns the quest stored at slot q on board. */
struct quest_t* return_quest(const struct quest_board* board, int q);

/** Returns 1 if quest q on board is currently in progress, 0 otherwise. */
unsigned int quest_in_progress(const struct quest_board* board, int q);

/** Returns the remaining duration in turns of quest q on board. */
unsigned int quest_remaining_duration(const struct quest_board* board, int q);

/** Returns 1 if player p is a winner for quest q on board, 0 otherwise. */
int quest_is_winner(const struct quest_board* board, int q, int p);

/** Returns the score awarded to player p for quest q on board. */
unsigned int quest_winner_score(const struct quest_board* board, int q, int p);

/** Returns the knight index assigned to s for player p on quest q. */
int return_assignement_player_knight(const struct quest_board* board,
                                     int p,
                                     int q,
                                     int s);

/** Returns the objet index of type assigned to slot for player p on
 *  quest q. */
int return_assignement_player_objet(const struct quest_board* board,
                                    int p,
                                    int q,
                                    int slot,
                                    int type);

/** Marks quest q on board as in progress with duration remaining turns. */
void start_quest_on_board(struct quest_board* board,
                          int q,
                          unsigned int duration);

/** Marks player p as a winner on quest q with score points. */
void set_quest_winner(struct quest_board* board,
                      int q,
                      int p,
                      unsigned int score);

/** Assigns knight index k to slot count for player p on quest q. */
void assignement_player_knight(struct quest_board* board,
                               int p,
                               int q,
                               int count,
                               int k);

/** Assigns objet index obj_idx of type to slot for player p on
 *  quest q. */
void assignement_player_objet(struct quest_board* board,
                              int p,
                              int q,
                              int slot,
                              int type,
                              int obj_idx);

#endif  // __EXALTEGRAAL_QUEST_PANEL_H__