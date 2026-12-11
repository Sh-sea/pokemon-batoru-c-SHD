#ifndef GAME_H
#define GAME_H
#define NAME_LENGTH 32

typedef struct {
    char atkName[NAME_LENGTH];
    char defName[NAME_LENGTH];
    double multiplier;
} TypeEffect;

typedef struct {
    char name[NAME_LENGTH];
    TypeEffect effects[19];
} Type;

typedef enum {
    PHYSICAL,
    SPECIAL
} MoveCategory;

typedef struct {
    char name[NAME_LENGTH];
    Type type;
    MoveCategory category;
    double power;
    int range;
} Move;

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    char name[NAME_LENGTH];
    Type types[2];
    int maxHP;
    double currentHP;
    int attack;
    int defense;
    int spAtk;
    int spDef;
    int speed;
    Move moves[4];
} Pokemon;

typedef struct {
    char name[NAME_LENGTH];
    Pokemon Pokemons[6];
    int currentIndex;
    Position position;
} Player;

typedef struct {
    int roundNumber;
    char summary[256];
} RoundLog;

int initializeTypes(Type types[18]);

Move *initializeMoves(Type types[18], int *moveCount);

Pokemon *initializePokemons(Type types[18], Move *moves, int moveCount, int *pokemonCount);

int initialize(Type types[18], Move **moves,int *moveCount, Pokemon **pokemons, int *pokemonCount, Player *p1, Player *p2);

int calculateDistance(Position a, Position b);

void printBoard(Player *p1, Player *p2);

double applyDamage(Player *attacker, Player *defender, Move *move);

int playRound(Player *p1, Player *p2, RoundLog *log, int number);

int game(Player *p1, Player *p2);

void freeMemory(Move *moves, Pokemon *pokemons);


#endif // GAME_H