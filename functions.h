#ifdef FUNCTIONS_H
#define FUNCTIONS_H
#include "structs.h"

void initializeTypes(Type types[18]);
void initializeMoves(Move **Moves,int *moveCount,Type types[18]);
void initializePokemons(Pokemon **Pokemons,int *pokemonCount,Type types[18],Move *Moves,int moveCount);
void initialize(Type Types[18], Move **Moves, Pokemon **Pokemons, Player *p1, Player *p2);

int calculateDistance(Position a ,Position b);
void printBoard(const Player *p1, const Player *p2);

#endif
