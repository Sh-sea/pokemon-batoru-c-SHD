#include <stdlib.h>
#include "game.h"

void freeMemory(Move *moves, Pokemon *pokemons){
    // Release the arrays allocated by initializePokemons() and initializeMoves()
    free(pokemons);
    free(moves);
}