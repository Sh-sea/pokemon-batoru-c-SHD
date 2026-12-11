#include <stdio.h>
#include <stdlib.h>
#include "game.h"

int main(void) {

    // The fundamental variables of the game
    Type Types[18];

    Move *Moves = NULL;
    Pokemon *Pokemons = NULL;

    int moveCount = 0;
    int pokemonCount = 0;

    Player Player1;
    Player Player2;

    // Preparing all the data and the players.
    int ok = initialize(   
        Types,
        &Moves, 
        &moveCount, 
        &Pokemons, 
        &pokemonCount, 
        &Player1, 
        &Player2);

    if (ok){
        ok = game(&Player1, &Player2);
    } else {
        printf("Failed to initialize the game.\n");
    }

    // Free the memory allocated by initializePokemons() and initializeMoves()
    freeMemory(Moves, Pokemons);
    
    return !ok;

    }