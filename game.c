#include <stdio.h>
#include <stdlib.h>
#include "game.h"

// Chech if at least one of the six Pokemon in the team able to battle?
static int livingPokemon(const Player *player) {

    for (int i = 0; i < 6; i++) {
        if (player->Pokemons[i].currentHP > 0) {
            return 1;
        }
    }
    return 0;        
}

int game(Player *p1, Player *p2) {
    RoundLog *history = NULL;
    int roundCount = 0;

    while (livingPokemon(p1) && livingPokemon(p2)) {
        // Expand the array by one RoundLog for the round to be played.
        int number = roundCount + 1;
        RoundLog *updated = realloc(history, (size_t)number * sizeof *history);

        if (updated == NULL) {
            printf("Could not allocate battle history.\n");
            free(history);
            return 0;
        }
        history = updated;

        printf("\nRound %d\n", number);

        if (!playRound(p1, p2, &history[roundCount], number)) {
            printf("Error: Could not play round.\n");
            free(history);
            return 0;
        }
         
        printf("%s\n", history[roundCount].summary);
        roundCount++;
    }

    // When the round ends, the player with remaining live Pokemon wins.
    const Player *winner = p1;
    if (!livingPokemon(p1)) {
        winner = p2;
    }

    printf("\nWinner: %s\nBattle history:\n", winner->name);
    for (int i = 0; i < roundCount; i++) {
        printf("Round %d: %s\n",
                history[i].roundNumber,
                history[i].summary);
    }

    free(history);
    return 1;
}