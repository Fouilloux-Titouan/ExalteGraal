#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#include "player.h"
#include "quest.h"
#include "quest_panel.h"

int main(int argc, char *argv[]) {
    unsigned int seed = (unsigned int)time(NULL);
    unsigned int quest_opt = 0;
    int nb_turns = 10;
    int verbose = 0;
    int opt;

    while ((opt = getopt(argc, argv, "s:q:n:v")) != -1) {
        switch (opt) {
            case 's':
                seed = (unsigned int)atoi(optarg);
                break;
            case 'q':
                quest_opt = (unsigned int)atoi(optarg);
                break;
            case 'n':
                nb_turns = atoi(optarg);
                if (nb_turns < 0) {
                    fprintf(stderr, "Erreur : nombre de tours négatif.\n");
                    return 1;
                }
                break;
            case 'v':
                verbose = 1;
                break;
            default:
                fprintf(stderr, "Usage : %s [-s seed] [-q quest_opt] [-n nb_turns] [-v]\n", argv[0]);
                return 1;
        }
    }

    srand(seed);

    struct player **players = init_players();
    initialize_quests(quest_opt);
    struct quest_board *board = generate_quest_board();

    if (verbose) {
        printf("####################### Exalté Graal #######################\n");
        printf("Paramètres : tours=%d, quêtes=%u, graine=%u", nb_turns, quest_opt, seed);
#ifdef UNIFORM_RANDOM_FUN
        printf(", bruit=UNIFORM");
#elif defined(GAUSSIAN_RANDOM_FUN)
        printf(", bruit=GAUSSIAN");
#endif
#ifdef TANH_TRANSFORM_FUN
        printf(", transform=TANH");
#elif defined(LINEAR_TRANSFORM_FUN)
        printf(", transform=LINEAR");
#endif
        printf("\n");
    }

    for (int current_turn = 1; current_turn <= nb_turns; current_turn++) {
        manage_turn(board, players);
        add_knight_to_player_if_needed(players, current_turn);
        unsigned int turn_difficulty = compute_turn_difficulty(players);
        fill_quest_board(board, turn_difficulty);

        if (verbose) {
            printf("####################### Tour n°%d (Difficulté : %u) #######################\n",
                   current_turn, turn_difficulty);
            printf("------------- Players --------------\n");
            print_players(players);
            printf("------------- Quests ---------------\n");
            print_quest_board(board);
        }

        affectations(players, board);

        if (verbose) {
            printf("------------- Affectations ----------\n");
            print_affectations(players, board);
        } else {
            print_turn_null(players, board, current_turn);
        }
    }

    print_end_game(players, verbose);
    return 0;
}