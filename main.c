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

    if (!ok) {
        printf("Initialization failed.\n");
    
    } else {

      if (!ok) {
        printf("Initialization failed.\n");
    } else {
        ok = game(&Player1, &Player2);
        }
    }
    
   
     // Free the dynamically allocated memory for Pokemons
    free(Pokemons);

    // Free the dynamically allocated memory for moves
    free(Moves); 

    return !ok;
}