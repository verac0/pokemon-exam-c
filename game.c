#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "functions.h"

//------------------------------------------------Types initialize 
void initializeTypes(Type Types[18]){
    File *fp = fopem("types.txt","r");
    int i,j;
    for (i =0; i <18; i++){
        if(fscanf(fp, "%s",Types[i].name)!=1){
            break;
        }
        for (j = 0; j < 18; j++) {
            strcpy(Types[i].effects[j].atkName, Types[i].name);
            fscanf(fp, "%s %lf", Types[i].effects[j].defName, &Types[i].effects[j].multiplier);
    }
    fclose(fp);
}
//----------------------------------------------------Moves initialize
void initializeMoves(Move **Moves.int *moveCount,Type Types[18]){
    FILE *fp=fopen("moves.txt","r");
    char moveName[];
    char typeName[];
    char categoryName[];
    float power;
    int count=0;
    while (fscanf(fp, "%s %s %s %f", moveName, typeName, categoryName, &power) == 4) {
        count++;
    }
    fclose(fp);
}

//-------------------------------------------------calculate dis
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

//-------------------------------------------------game board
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

    printf("1: %s HP: %d/%d Pos: (%d ,%d)\n", pokemon1->name, pokemon1->currentHP, pokemon1->maxHP, p1->position.x, p1->position.y);
    printf("2: %s HP: %d/%d Pos: (%d,%d)\n", pokemon2->name, pokemon2->currentHP, pokemon2->maxHP, p2->position.x, p2->position.y);
    printf("Distance: %d\n\n", calculateDistance(p1->position, p2->position));
}
/*
1- Struct definitions---------------done
2- initializeTypes--------------done?tekrar kontrol et 
3- initializeMoves (with dynamic allocation)--------
4- initializePokemons (with dynamic allocation-------
5- initialize------
6- printBoard and calculateDistance---------------tekrar kontrol et 
7- round and applyDamage-------------
8- game with the battle history------------
9- freeMemory and memory leak fixes---------
F- Scanned report------------
*/
