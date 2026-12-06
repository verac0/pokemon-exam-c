#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "functions.h"

//2------------------------------------------------Types initialize 
void initializeTypes(Type Types[18]){
    File *fp = fopen("types.txt","r");
    int i,j;
    if (fp == NULL){
        printf("!!ERROR!! Can't open types.txt\n");
        exit(1);
    }
    for (i =0; i <18; i++){
        if(fscanf(fp, "%s",Types[i].name)!=1){
            break;
        }
        for (j = 0; j < 18; j++){
            strcpy(Types[i].effects[j].atkName, Types[i].name);
            fscanf(fp, "%s %lf", Types[i].effects[j].defName, &Types[i].effects[j].multiplier);
        }
    }
    fclose(fp);
}
//3----------------------------------------------------Moves initialize
void initializeMoves(Move **Moves.int *moveCount,Type Types[18]){
    FILE *fp=fopen("moves.txt","r");
    if (fp == NULL){
        printf("!!ERROR!! Can't open moves.txt\n");
        exit(1);
    }
    char moveName[40];
    char typeName[20];
    char categoryName[20];
    float power;
    int count=0;
    while (fscanf(fp, "%s %s %s %f", moveName, typeName, categoryName, &power) == 4){
        count++;
    }
    fclose(fp);
}
//4-----------------------------------------------------Pokemon initialize
void initializePokemon(Pokemon **Pokemons,int *pokemonCount,Type Types[18],Move Moves[],int moveCount){
    FILE *fp=fopen("pokemon.txt","r");
    char pokemonName[40];
    char type1Name[20];
    char type2Name[20];
    int hp,atk,def,spAtk,spDef,speed;
    int count=0;
    while (fscanf(fp, "%s %s %s %d %d%d %d %d %d", pokemonName, type1Name, type2Name, &hp, &atk, &def, &spAtk, &spDef, &speed) == 9){
        count++;
    }
    fclose(fp);
}
//5-----------------------------------------------------Inıtialize
void initialize(Type Types[18],Move **Moves,int *moveCount,Pokemon **Pokemons,int *pokemonCount,Player *Player1,Player *Player2){
    srand(time(NULL));
    initializeTypes(Types);
    initializeMoves(Moves,moveCount,Types);
    initializePokemon(Pokemons,pokemonCount,Types,*Moves,*moveCount);

    strcpy(p1->name,"Player 1");
    strcpy(p1->name,"Player 1");
    //_______start point
    p1->position.x=0;
    p1->position.y=4;
    p2->position.x=9;   
    p2->position.y=4;

}
//6-------------------------------------------------Calculate distance
int calculateDistance(Position first, Position second){
    int dx = first.x -second.x;
    int dy = first.y - second.y;
    if(dx <0){
        dx = -dx;
    }
    if(dy <0){
        dy = -dy;
    }
    return dx+dy;
}

//6-------------------------------------------------Game board
void printBoard(const Player *p1, const Player *p2) {
    char board[10][10];
    const Pokemon *pokemon1;
    const Pokemon *pokemon2;
    int x,y;
    for (y = 0; y <10; y++) {
        for (x = 0; x <10; x++) {
            board[y][x] = '.';
        }
    }
    board[p1->position.y][p1->position.x] = '1';
    board[p2->position.y][p2->position.x] = '2';
  
    printf("\n  ");
    for (x = 0; x <10;x++) {
        printf("%d ",x);
    }
    printf("\n");
    for (y =0; y <10;y++) {
        printf("%d ",y);
        for (x = 0; x <10;x++) {
            printf("%c ", board[y][x]);
        }
        printf("\n");
    }
    pokemon1 = &p1->Pokemons[p1->currentIndex];
    pokemon2 = &p2->Pokemons[p2->currentIndex];

    printf("1: %s HP: %d/%d Position:(%d ,%d)\n", pokemon1->name, pokemon1->currentHP, pokemon1->maxHP, p1->position.x, p1->position.y);
    printf("2: %s HP: %d/%d Position:(%d,%d)\n", pokemon2->name, pokemon2->currentHP, pokemon2->maxHP, p2->position.x, p2->position.y);
    printf("Distance: %d\n\n", calculateDistance(p1->position, p2->position));
}
/*
1- Struct definitions---------------done
2- initializeTypes--------------O
3- initializeMoves (with dynamic allocation)--------O
4- initializePokemons (with dynamic allocation-------O
5- initialize------
6- printBoard and calculateDistance---------------done?tekrar kontrol et 
7- round and applyDamage-------------
8- game with the battle history------------
9- freeMemory and memory leak fixes---------
F- Scanned report------------
*/
