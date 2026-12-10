#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "game.h"

Move *initializeMoves(Type types[18], int *moveCount) {

    *moveCount = 0;

    FILE *file = fopen("moves.txt", "r");

    if (file == NULL) {
        printf("Error: Could not open moves.txt\n");
        return NULL;
    }

    char line[128];
    int count = 0;

    while (fgets(line, sizeof(line), file) != NULL) {
        count++;
    }

    if (count == 0) {
        printf("Error: No moves found in moves.txt\n");
        fclose(file);
        return NULL;
    }

    // Rewind the file pointer to the beginning of the file to read the other information of moves.
    rewind(file);

    // Allocate dynamic memory equal to the number of moves
    Move *moves = malloc(count * sizeof(Move));

    if (moves == NULL) {
        printf("Error: Memory allocation failed for moves\n");
        fclose(file);
        return NULL;
    }

    int i;

    // Read moves from the file
    for (i = 0; i < count; i++) {
        
        char typeName[NAME_LENGTH];
        char category[NAME_LENGTH];

        Move *m = &moves[i];

          if (fgets(line, sizeof(line), file) == NULL ||
            sscanf(line, "%31s %31s %31s %lf",
                   m->name, typeName,
                   category, &m->power) != 4) {
            break;
        }


        //Looking for the move type in the types array

        int j;

        for (j = 0; j < 18; j++) {
            if (strcmp(typeName, types[j].name) == 0) {
                m->type = types[j];
                break;
            }
        }

        if (j == 18) {
            break;
        }

        //Range of Physical moves is 2
        if (strcmp(category, "Physical") == 0) {
            m->category = PHYSICAL;
            m->range = 2;
        }
        //Range of Special moves is 4
        else if (strcmp(category, "Special") == 0) {
            m->category = SPECIAL;
            m->range = 4;
        }
        else {
            break;
        }
    }

    fclose(file);

    if (i < count) {
        printf("Error: Invalid move data in moves.txt\n");
        free(moves);
        return NULL;
    }

    // Passing the actual number of moves to the main function.
    *moveCount = count;
    return moves;

}
