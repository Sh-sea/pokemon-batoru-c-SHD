#include <stdio.h>
#include "game.h"

int main(void) {
    Type types[18];

    if (!initializeTypes(types)) {
        printf("Failed to initialize types.\n");
        return 1;
    }

    // Test for Fire type against Grass type

    printf("%s -> %s: %.1f\n", 
        types[1].name, 
        types[1].effects[3].defName, 
        types[1].effects[3].multiplier);

    return 0;
}