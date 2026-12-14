#ifndef __EXALTEGRAAL_QUEST_PANEL_H
#define __EXALTEGRAAL_QUEST_PANEL_H

#include "player.h"

#define BOARD_MAX_QUESTS (2 * NUM_PLAYERS)
#define BOARD_MAX_TIME 3

struct player;
struct quest_board;

// Create a quest panel filled with invalid quests
struct quest_board *generate_quest_board(void);

// Fill the quest panel with random quests of level >= turn_difficulty
void fill_quest_board(struct quest_board *quest_board, unsigned int turn_difficulty);

// Process ongoing quests and knight occupancy at the start of a turn
void manage_turn(struct quest_board *quest_board, struct player **players);

// Print the quests on the board
void print_quest_board(const struct quest_board *quest_board);

// Getters & Setters
struct quest_t *return_quest(const struct quest_board *board, int q);
unsigned int quest_in_progress(const struct quest_board *board, int q);
unsigned int quest_remaining_duration(const struct quest_board *board, int q);
int quest_is_winner(const struct quest_board *board, int q, int p);
unsigned int quest_winner_score(const struct quest_board *board, int q, int p);
int return_assignement_player_knight(const struct quest_board *board, int p, int q, int s);

void start_quest_on_board(struct quest_board *board, int q, unsigned int duration);
void set_quest_winner(struct quest_board *board, int q, int p, unsigned int score);
void assignement_player_knight(struct quest_board *board, int p, int q, int count, int k);

#endif