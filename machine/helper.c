#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#include "quest.h"

struct quest_t;

int main(int argc, char *argv[]){
    srand(time(NULL));

    int dur = 2;
    int slo = 2;
   
    int NUM_QUESTS = 4;
    if (argc==2) NUM_QUESTS = atoi(argv[1]);

    struct quest_t *quest[NUM_QUESTS];
    for (int i=0; i<NUM_QUESTS; i++){
        quest[i] = generate_random_quest(dur, slo, 10*(i));
        printf("(LVL: %d) '%s' Dur: %d / Slots:%d\n", 10*i, quest_name(quest[i]), quest_duration(quest[i]), quest_slots(quest[i]));
    }

    /////////////////////////////////////////////////
    unsigned int max = 0;
    int a[dur];
    for (int i= 0; i<dur; i++){
        a[i]=0;
    }
        printf("dd\n");

    for (int i= 0; i<NUM_QUESTS; i++){
        if ( quest_duration(quest[i]) > max) max =  quest_duration(quest[i]) ;
        a[ quest_duration(quest[i]) -1]++;
    }
    printf("Quests by duration (max_duration=%d)\n", max);
    for (int i= 0; i<dur; i++){
        printf("%d : %d\n", i+1, a[i]);
    }

    /////////////////////////////////////////////////
    max = 0;
    int b[slo];
    for (int i= 0; i<slo; i++){
        b[i]=0;
    }

    for (int i= 0; i<NUM_QUESTS; i++){
        if ( quest_slots(quest[i]) > max) max =  quest_slots(quest[i]) ;
        b[ quest_slots(quest[i]) -1]++;
    }
    printf("Quests by slots (max_slots=%d)\n", max);
    for (int i= 0; i<slo; i++){
        printf("%d : %d\n", i+1, b[i]);
    }
    //////////////////////////////////////////////
    
    return 0;
}