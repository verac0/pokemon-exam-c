#ifdef FUNCTIONS_H
#define FUNCTIONS_H
#include "structs.h"

void initializeTypes(Type types[]);
void initializeMoves(Move **Moves,const Type types[]);
void initializePokemons(Pokemon **Pokemons,int *pokemonCount,const Type types[],const Move moves[]);
int calculateDistance(Position a ,Position b);
void printBoard(const Player *p1, const Player *p2);
void initialize(Type types[],Move **Moves,Pokemon **Pokemons);
#endif
