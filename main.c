#include <stdio.h>
#include <stdlib.h>
#include "game.h"

int main(void) {
    Type types[18];
    int moveCount;

    if (!initializeTypes(types)) {
        printf("Failed to initialize types.\n");
        return 1;
    }

    // Load moves from the file dynamically
    Move *moves = initializeMoves(types, &moveCount);

    if (moves == NULL) {
        printf("Failed to initialize moves.\n");
        return 1;
    }

    // Test the number of moves loaded
    printf("Moves: %d\n", moveCount);

    // Test for the first move loaded
    printf("%s -> %s: %.1f, range: %d\n", 
        moves[0].name, 
        moves[0].type.name, 
        moves[0].power, 
        moves[0].range);

    // Free the dynamically allocated memory for moves
    free(moves); 

    return 0;
}