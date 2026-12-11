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

      // Commit 7 test, Play a round and show the result.  
      RoundLog log;
      ok = playRound(&Player1, &Player2, &log, 1);
      if (ok) {
        printf("Round %d: %s\n", log.roundNumber, log.summary);
        printBoard(&Player1, &Player2);
      } 
    }
    
   
     // Free the dynamically allocated memory for Pokemons
    free(Pokemons);

    // Free the dynamically allocated memory for moves
    free(Moves); 

    return !ok;
}