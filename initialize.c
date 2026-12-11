#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "game.h"

int initialize(Type types[18],
               Move **moves,
               int *moveCount,
               Pokemon **pokemons,
               int *pokemonCount,
               Player *p1,
               Player *p2) {

    // Start the random number generation once at the beginning of the game.
    srand((unsigned int)time(NULL));            

    // Load Pokemon types from the file
    if (!initializeTypes(types)) {
        printf("Failed to initialize types.\n");
        return 0;
    }

    // Load moves 
    *moves = initializeMoves(types, moveCount);

    if (*moves == NULL) {
        printf("Failed to initialize moves.\n");
        return 0;
    }

    // Load Pokemons
    *pokemons = initializePokemons(types, *moves, *moveCount, pokemonCount);

    if (*pokemons == NULL || *pokemonCount < 12) {
        return 0;
    }

    // Initialize players
    strcpy(p1->name, "Player1");
    strcpy(p2->name, "Player2");

    // Starting index
    p1->currentIndex = 1;
    p2->currentIndex = 1;

    // Starting coordinates for Player 1
    p1->position.x = 0;
    p1->position.y = 4;

    // Starting coordinates for Player 2
    p2->position.x = 9;
    p2->position.y = 4;

    int chosen[12];

    // Number of Pokemon selected so far
    int n = 0;

    while (n < 12) {
        
        // Generate a random index for the Pokemon
        int index = rand() % *pokemonCount;

        int j;

        // Check if the Pokemon has already been chosen
        for (j = 0; j < n; j++) {
            if (chosen[j] == index) {
                break;
            }
        }

        // If the Pokemon has not been chosen
        if (j == n) {
            chosen[n] = index;

            // The first 6 Pokemon are assigned to Player1
            if (n < 6) {
                p1->Pokemons[n] = (*pokemons)[index];
            }
            
            // The next 6 Pokemon are assigned to Player2
            else {
                p2->Pokemons[n - 6] = (*pokemons)[index];
            }

            n++;
        }
    }
        // Successfully initialization
        return 1;
}  