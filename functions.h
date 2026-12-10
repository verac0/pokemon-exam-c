#ifndef FUNCTIONS_H
#define FUNCTIONS_H
#include "structs.h"
#define round playRound

Type findType(Type Types[18], char name[40]);
int hasAlivePokemon(Player *p);
void initializeTypes(Type types[18]);
void initializeMoves(Move **Moves,int *moveCount,Type types[18]);
void initializePokemon(Pokemon **Pokemons,int *pokemonCount,Type types[18],Move *Moves,int moveCount);
void initialize(Type Types[18],Move **Moves,int *moveCount,Pokemon **Pokemons,int *pokemonCount,Player *p1, Player *p2);

int calculateDistance(Position pos1 ,Position pos2);
void printBoard(const Player *p1, const Player *p2);
void applyDamage(Player *attacker, Player *defender, int moveIndex, char text[120]);
void round(Player *p1,Player *p2 ,int roundNumber,RoundLog *log);
void game(Player *p1,Player *p2);
void freeMemory(Move **Moves, Pokemon **Pokemons);
#endif
