#ifdef FUNCTIONS_H
#define FUNCTIONS_H
#define round playRound
#include "structs.h"
#define round playRound

void findType(Type Types[18], char name[40]);
void hasAlivePokemon(Player *p);
void initializeTypes(Type types[18]);
void initializeMoves(Move **Moves,int *moveCount,Type types[18]);
void initializePokemons(Pokemon **Pokemons,int *pokemonCount,Type types[18],Move *Moves,int moveCount);
void initialize(Type Types[18], Move **Moves,Pokemon **Pokemons,int *moveCount,int *pokemonCount, Player *p1, Player *p2);

int calculateDistance(Position pos1 ,Position pos2);
void printBoard(Player p1, Player p2);
void applyDamage(Player *attacker, Player *defender, int moveIndex, char text[120]);
void round(Player *p1,Player *p2 ,int roundNumber,RoundLog *log);
void game(Player *p1,Player *p2);
void freeMemory(Move **Moves, Pokemon **Pokemons);
#endif
