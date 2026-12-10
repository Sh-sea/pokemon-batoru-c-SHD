#include <stdio.h>
#include <string.h>
#include "game.h"


int initializeTypes(Type types[18]) {
    // Implementation for initializing types
    FILE *file = fopen("types.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open types.txt\n");
        return 0;
    }
    
    for (int i = 0; i < 18; i++) {
        if (fscanf(file, "%31s", types[i].name) != 1) {
            printf("Error: Could not read type name for type %d\n", i);
            fclose(file);
            return 0;
        }
        for (int j = 0; j < 18; j++) {

             TypeEffect *effect = &types[i].effects[j];

            if (fscanf(file, "%31s %lf", effect->defName, &effect->multiplier) != 2) {
                fclose(file);
                return 0;
            }
            strcpy(effect->atkName, types[i].name); // Set atkName to the type's name
        }

        TypeEffect *none= &types[i].effects[18];
        strcpy(none->atkName, types[i].name);
        strcpy(none->defName, "None");
        none->multiplier = 1.0;
    }
    fclose(file);
    return 1;
}