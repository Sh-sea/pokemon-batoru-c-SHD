#include <stdio.h>
#include <stdlib.h>
#include "game.h"

int main(void) {
    Type types[18];
    int moveCount;
    int pokemonCount;
    

    // Load types from the file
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

    // Load Pokemons from the file dynamically
    Pokemon *pokemons = initializePokemons(types, moves, moveCount, &pokemonCount);

    if (pokemons == NULL) {
        printf("Failed to initialize Pokemons.\n");
        free(moves); // Free the moves memory before exiting
        return 1;
    }

    // Test the number of Pokemons loaded
    printf("Pokemons: %d\n", pokemonCount);

    // Test for the first Pokemon loaded
    Pokemon *first = &pokemons[0];

    printf("%s %s/%s HP %.0f/%d\n", 
        first->name, 
        first->types[0].name, 
        first->types[1].name, 
        first->currentHP, 
        first->maxHP);

    for (int i = 0; i < 4; i++) {
        printf("%s\n", first->moves[i].name);
    }

     // Free the dynamically allocated memory for Pokemons
    free(pokemons);

    // Free the dynamically allocated memory for moves
    free(moves); 

    return 0;
}