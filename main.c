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

        // Testing the names and locations of the players
        printf("%s (%d,%d) | %s (%d,%d)\n", 
            Player1.name, Player1.position.x, Player1.position.y,
            Player2.name, Player2.position.x, Player2.position.y);

        // Printing the names of the Player's Pokemons
        for (int i = 0; i < 6; i++) {
            printf("%d. %-15s | %s\n", 
                i + 1, 
                Player1.Pokemons[i].name, 
                Player2.Pokemons[i].name);
        }
    }
   
     // Free the dynamically allocated memory for Pokemons
    free(Pokemons);

    // Free the dynamically allocated memory for moves
    free(Moves); 

    return !ok;
}