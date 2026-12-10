#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "game.h"

Pokemon *initializePokemons(Type types[18], Move *moves, int moveCount, int *pokemonCount) {

    *pokemonCount = 0;

    if (moves == NULL || moveCount < 4) {
        printf("Error: Invalid moves data provided for initializing Pokemons\n");
        return NULL;
    }

    FILE *file = fopen("pokemon.txt", "r");

    if (file == NULL) {
        printf("Error: Could not open pokemon.txt\n");
        return NULL;
    }

    char line[128];
    int count = 0;

    while (fgets(line, sizeof(line), file) != NULL) {
        count++;
    }

    if (count == 0) {
        printf("Error: No Pokemons found in pokemons.txt\n");
        fclose(file);
        return NULL;
    }

    // Rewind the file pointer to the beginning of the file to read the other information of Pokemons.
    rewind(file);

    // Allocate dynamic memory equal to the number of Pokemons
    Pokemon *pokemons = malloc(count * sizeof(Pokemon));   

    if (pokemons == NULL) {
        printf("Error: Memory allocation failed for Pokemons\n");
        fclose(file);
        return NULL;
    }

    // For Pokemons that do not have a second type, create the 'None' type
    Type none = {0};
    strcpy(none.name, "None");

    for (int j = 0; j < 19; j++) {
        strcpy(none.effects[j].atkName, "None");
        strcpy(none.effects[j].defName, types[0].effects[j].defName); 
        none.effects[j].multiplier = 1.0;
    }

    int i;

    // Read Pokemon's information from the file
    for(i = 0; i < count; i++) {
        
        Pokemon *p = &pokemons[i];

        char type1[NAME_LENGTH];
        char type2[NAME_LENGTH];

        if (fgets(line, sizeof(line), file) == NULL ||
            sscanf(line, "%31s %31s %31s %d %d %d %d %d %d",
                p->name, type1, type2,
                &p->maxHP, &p->attack, &p->defense,
                &p->spAtk, &p->spDef, &p->speed) != 9) {
            break;
        }

        //Pokemon's health is set to its maximum health at the beginning of the game
        p->currentHP = p->maxHP;

        int a = -1;
        int b = -1;

        for (int j = 0; j < 18; j++) {
            if (strcmp(type1, types[j].name) == 0) {
                a = j;
            }
            if (strcmp(type2, types[j].name) == 0) {
                b = j;
            }
        }

        if (a == -1) {
            printf("Error: Type %s not found for Pokemon %s\n", type1, p->name);
            break;
        }

        p->types[0] = types[a];

        if (strcmp(type2, "-") == 0) {
            p->types[1] = none;
        } else if (b != -1) {
            p->types[1] = types[b];
        } else {
            printf("Error: Type %s not found for Pokemon %s\n", type2, p->name);
            break;
        }

        int chosen[4];

        int n = 0;

        while (n < 4) {
            int index = rand() % moveCount;

            int j;

            for (j = 0; j < n; j++) {
                if (chosen[j] == index) {
                    break;
                }
            }

            if (j == n) {
                chosen[n] = index;
                p->moves[n] = moves[index];
                n++;
            }
        }
    }

    fclose(file);

    if (i != count) {
        free(pokemons);
        return NULL;
    }

    *pokemonCount = count;

    return pokemons;
}
    