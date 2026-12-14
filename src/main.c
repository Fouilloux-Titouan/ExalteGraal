#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#include "player.h"
#include "quest.h"
#include "quest_panel.h"

int main(int argc, char *argv[]) {
    int seed = time(NULL);
    unsigned int quest_param = 0;
    unsigned int num_turns = 10;

    int option;
    while ((option = getopt(argc, argv, "s:q:n:")) != -1) {
        switch (option) {
            case 's':
                seed = atoi(optarg);
                break;
            case 'q':
                quest_param = atoi(optarg);
                break;
            case 'n':
                num_turns = atoi(optarg);
                break;
            default:
                printf("Usage: ./project [-s seed] [-q quest_param] [-n turns]\n");
                return 1;
        }
    }

    srand(seed);
    printf("####################### Exalté Graal #######################\n");

    struct player **players = init_players();
    initialize_quests(quest_param);
    struct quest_board *board = generate_quest_board();

    unsigned int current_turn = 1;
    while (current_turn <= num_turns) {
        printf("####################### Tour n°%d ###########################\n", current_turn);

        manage_turn(board, players);

        printf("------------- Players --------------\n");
        add_knight_to_player_if_needed(players, (int)current_turn);
        print_players(players);

        printf("------------- Quests ---------------\n");
        unsigned int turn_difficulty = compute_turn_difficulty(players);
        fill_quest_board(board, turn_difficulty);
        print_quest_board(board);

        printf("------------- Affectations ----------\n");
        affectations(players, board);
        print_affectations(players, board);

        current_turn++;
    }
    printf("##################### Fin de la partie #####################\n");

    unsigned int max_score = 0;
    for (int p = 0; p < NUM_PLAYERS; p++) {
        printf("%s : %u points\n", name_player(players, p), score_player(players, p));
        if (score_player(players, p) > max_score) {
            max_score = score_player(players, p);
        }
    }

    printf("Vainqueur(s) :");
    for (int p = 0; p < NUM_PLAYERS; p++) {
        if (score_player(players, p) == max_score) {
            printf(" %s", name_player(players, p));
        }
    }
    printf(" (%u points)\n", max_score);

    return 0;
}