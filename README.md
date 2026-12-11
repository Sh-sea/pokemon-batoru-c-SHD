# Pokemon Batoru

A two-player, turn-based Pokemon strategy game written in C.

## Build and run

Open a terminal in the project folder containing the C source files,
types.txt, moves.txt, and pokemon.txt.

```sh
gcc -Wall -Werror -Wextra *.c -o project
./project
```

On Windows with GCC and PowerShell:

```powershell
gcc -Wall -Werror -Wextra main.c types.c moves.c pokemon.c initialize.c board.c battle.c game.c memory.c -o project.exe
.\project.exe
```

At the start of the game, each player receives a team of six Pokemon
chosen at random from a pool of 1,015. All 12 team members are unique.
Each player has one active Pokemon on the 10×10 board, and each Pokemon
knows four different moves.

Physical moves use the attacker's Attack stat and the defender's Defense
stat. Special moves use Special Attack and Special Defense. A move can
only hit a target within its range, and the defender's types affect how
much damage it takes. A move also gains a damage bonus when its type
matches one of the attacker's types.

Each turn, choose 1 to attack, 2 to switch Pokemon, or 3 to move.
When one team has no Pokemon left with HP above zero, the game prints
the winner and the complete battle history.