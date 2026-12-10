#include <stdlib.h>
#include "functions.h"
#include <time.h>

int main(void){
    srand(time(NULL));
    Tyep Types[18];
    Move *Moves =NULL;
    int moveCount=0;
    Pokemon *Pokemons=NULL;
    int pokemonCount=0;
    Player p1, p2;
    initialize(Types, &Moves,&moveCount,&Pokemons,&pokemonCount,&p1,&p2);
    game(&p1,&p2);
    freeMemory(&Moves,&Pokemons);
    return 0;
}
