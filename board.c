#include <stdio.h>
#include "game.h"

// Calculate the Manhattan distance between two Pokemons
int calculateDistance(Position a, Position b) {
    
    // Calculate the differences in x and y coordinates
    int dx = a.x - b.x;
    int dy = a.y - b.y;

    // Absolute value of dx
    if (dx < 0) {
        dx = -dx; 
    } 
      

    // Absolute value of dy
    if (dy < 0) {
        dy = -dy;
    }
  
    // Manhattan distance
    return dx + dy;
}

// Print the Game Board to the Screen
void printBoard(Player *p1, Player *p2) {

    Pokemon *first = &p1->Pokemons[p1->currentIndex - 1];
    Pokemon *second = &p2->Pokemons[p2->currentIndex - 1];

    printf("   ");

    // Column numbers on X-axis
    for (int x = 0; x < 10; x++) {
        printf(" %d", x);
    }

    printf("\n");

     // Row numbers on Y-axis
    for (int y = 0; y < 10; y++) {

        printf("%d  ", y);

        for (int x = 0; x < 10; x++) {

            if (x == p1->position.x && y == p1->position.y) {
                printf(" 1");
            } else if (x == p2->position.x && y == p2->position.y) {
                printf(" 2");
            } else {
                printf(" .");
            }
        }

        printf("\n");
    }
    
    // Active Pokemon Information of Player 1
    printf("\n1: %-12s HP %g/%d (%d,%d)\n",
            first->name, 
            first->currentHP, first->maxHP,
            p1->position.x, p1->position.y); 
    
    // Active Pokemon Information of Player 2
    printf("2: %-12s HP %g/%d (%d,%d)\n",
            second->name, 
            second->currentHP, second->maxHP,
            p2->position.x, p2->position.y);

    // Display the distance between the two active Pokemons
    printf("Distance: %d\n",
            calculateDistance(p1->position, p2->position));
}   
        