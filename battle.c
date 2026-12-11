#include <stdio.h>
#include <string.h>
#include "game.h"

//PLayer select 1-6
static Pokemon *active(Player *p) {
    return &p->Pokemons[p->currentIndex - 1];      
}

// Each attack type has a multiplier for 18 defense types and None.
static double effect(Move *move, Type *type) {
    for (int i = 0; i < 19; i++) {
        if (strcmp(move->type.effects[i].defName, type->name) == 0) {
            return move->type.effects[i].multiplier;
        }
    }
    return 1.0;
}

// A negative result indicates being out of range, while zero indicates an ineffective attack.
double applyDamage(Player *attacker, Player *defender, Move *move) {
    int distance = calculateDistance(attacker->position, defender->position);
    if (distance > move->range) {
        printf("%s is out of range! (distance %d, range %d)\n", 
               move->name, distance, move->range);
        return -1.0;
    }

    Pokemon *a = active(attacker);
    Pokemon *d = active(defender);

    double attack = a->attack;
    double defense = d->defense;
    if (move->category == SPECIAL) {
        attack = a->spAtk;
        defense = d->spDef;
    }

    double stab = 1.0;
    if (strcmp(move->type.name, a->types[0].name) == 0 || 
        strcmp(move->type.name, a->types[1].name) == 0) {
        stab = 1.5;
    }

    double damage = move->power * (attack / defense)
                    * effect(move, &d->types[0]) 
                    * effect(move, &d->types[1]) 
                    * stab;
    
    if (damage > d->currentHP) damage = d->currentHP;
    d->currentHP -= damage;
    return damage;
}

// Ask again for invalid selections.
static int choose(int limit) {
    char line[128], extra;
    int value;
    while (1) {
        printf("Choose (1-%d): ", limit);
        if (fgets(line, sizeof(line), stdin) == NULL) return 0;
        if (sscanf(line, "%9d %c", &value, &extra) == 1 &&
            value >= 1 && value <= limit) return value;
    }
}

// Once you have received the choices from both players, save them.
typedef struct {
    int action;
    int choice;
    Position target;
} Action;

static int details (Player *p, Player *other, Action *a) {
    printf("%s\n", p->name);
    // Show the active Pokemon's four moves and save the player's attack choice.
    if (a->action == 1) {
        for (int i = 0; i < 4; i++) {
            Move *m = &active(p)->moves[i];
            printf("%d - %s (range %d)\n", i + 1, m->name, m->range);
        }
        a->choice = choose(4);
        return a->choice != 0;
    }

    // Let the player choose a Pokemon to switch to.
    if (a->action == 2) {
        // Check all six team members.
        for (int i = 0; i < 6; i++) {
            // Show the team number and name of each Pokemon that can battle.
            if (p->Pokemons[i].currentHP > 0) {
                printf("%d - %s\n", i + 1, p->Pokemons[i].name);
            }
        }
        // Ask again if the chosen Pokemon has fainted.
        do {
            a->choice = choose(6);
            if (a->choice == 0) return 0;
        } while (p->Pokemons[a->choice - 1].currentHP <= 0);
        return 1;
    }

    // Keep the input line and check for extra characters.
    char line[128], extra;
    // Ask for a target until the player enters a valid position.
    while (1) {
        printf("Target x y: ");
        if (fgets(line, sizeof(line), stdin) == NULL) return 0;
        // Read two coordinates inside the board.
        int x, y;
        if (sscanf(line, "%9d %9d %c", &x, &y, &extra) != 2) continue;
        if (x < 0 || x > 9 || y < 0 || y > 9) continue;
        // Accept a target one to three cells away if the opponent is not there.
        a->target.x = x;
        a->target.y = y;
        int distance = calculateDistance(p->position, a->target);
        if (distance >= 1 && distance <= 3 &&
            calculateDistance(other->position, a->target) != 0) return 1;
    }
}

// Find the next team member that can replace a fainted Pokemon.
static void replaceFainted(Player *p) {
    if (active(p)->currentHP > 0) return;
    // Check the other five Pokemon and wrap around at the end of the team.
    for (int i = 0; i < 5; i++) {
        int index = (p->currentIndex + i) % 6;
        // Make the first Pokemon with HP left active.
        if (p->Pokemons[index].currentHP > 0) {
            p->currentIndex = index + 1;
            return;
        }
    }
}

// Play one round and save both players' results.
int playRound(Player *p1, Player *p2, RoundLog *log, int number) {
    Player *players[2] = {p1, p2};
    Action actions[2] = {0};
    char notes[2][96] = {0};
    printBoard(p1, p2);

    // Ask both players for their main action first.
    for (int i = 0; i < 2; i++) {
        printf("%s: 1 - Attack, 2 - Change Pokemon, 3 - Move\n", players[i]->name);
        actions[i].action = choose(3);
        if (actions[i].action == 0) return 0;
    }
    // Read the details of each action before applying either one.
    for (int i = 0; i < 2; i++) {
        if (!details(players[i], players[1-i], &actions[i])) return 0;
    }

    // Handle both players' switches before movement.
    for (int i = 0; i < 2; i++) {
        // Switch the active Pokemon and record its name.
        if (actions[i].action == 2) {
            players[i]->currentIndex = actions[i].choice;
            sprintf(notes[i], "switched to %.31s", active(players[i])->name);
        }
    }

    // Give the first player priority when both Pokemon have the same speed.
    int fast = 0;
    if (active(p2)->speed > active(p1)->speed) fast = 1;

    // Move the faster Pokemon first.
    for (int turn = 0; turn < 2; turn++) {
        int i = (fast + turn) % 2;
        if (actions[i].action != 3) continue;
        Position target = actions[i].target;
        // Cancel the move if the opponent occupies the target.
        if (calculateDistance(target, players[1-i]->position) == 0) {
            strcpy(notes[i], "move cancelled");
        } else {
            // Move to the open cell and record its coordinates.
            players[i]->position = target;
            sprintf(notes[i], "moved to (%d,%d)", target.x, target.y);
        }
    }

    // Resolve attacks in speed order using the current positions.
    for (int turn = 0; turn < 2; turn++) {
        int i = (fast + turn) % 2;
        if (actions[i].action != 1) continue;
        Pokemon *p = active(players[i]);
        // Skip the attack if the Pokemon has already fainted.
        if (p->currentHP <= 0) {
            sprintf(notes[i], "%.31s fainted", p->name);
            continue;
        }
        // Apply the selected move to the opponent.
        Move *m = &p->moves[actions[i].choice - 1];
        double damage = applyDamage(players[i], players[1-i], m);
        // Record a miss when the target is out of range.
        if (damage < 0) {
            sprintf(notes[i], "%.31s used %.31s (miss)", p->name, m->name);
        } else {
            // Record how much HP the opponent lost.
            sprintf(notes[i], "%.31s used %.31s (%.4g damage)", p->name, m->name, damage);
        }
    }

    // Replace fainted Pokemon after both attacks.
    replaceFainted(p1);
    replaceFainted(p2);
    // Save the round number and both action summaries.
    log->roundNumber = number;
    sprintf(log->summary, "P1: %.90s | P2: %.90s", notes[0], notes[1]);
    return 1;
}
