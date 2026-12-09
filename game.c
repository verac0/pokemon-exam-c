#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "functions.h"
#include <time.h>

//2------------------------------------------------Initialize Types
void initializeTypes(Type Types[18]){
    FILE *fp = fopen("types.txt","r");
    int i,j;
    for (i =0; i <18; i++){
        if(fscanf(fp, "%s",Types[i].name)!=1){
            exit(1);
        }
        for (j = 0; j < 18; j++){
            strcpy(Types[i].effects[j].atkName, Types[i].name);
            fscanf(fp, "%s %lf", Types[i].effects[j].defName, &Types[i].effects[j].multiplier);
            exit(1);
        }
    }
    fclose(fp);
}
//3----------------------------------------------------Inıtialize Moves
void initializeMoves(Move **Moves,int *moveCount,Type Types[18]){
    FILE *fp=fopen("moves.txt","r");
    int i,j;
    char moveName[40], typeName[20], categoryName[20];
    float power;
    int count=0;
    while (fscanf(fp, "%s %s %s %f", moveName, typeName, categoryName, &power) == 4){
        count++;
    }
    *Moves =(Move*)malloc(count * sizeof(Move));
    rewind(fp);

    for(i = 0; i < count; i++) {
        strcpy((*Moves)[i].name, moveName);
        (*Moves)[i].power = power;
        for(j = 0; j < 18; j++) {
            if (strcmp(Types[j].name, typeName) == 0) {
                (*Moves)[i].type = Types[j];
                break;
            }
        }
        if(strcmp(categoryName, "Physical") == 0) {
            (*Moves)[i].category = PHYSICAL;
            (*Moves)[i].range = 2;
        }else{
            (*Moves)[i].category = SPECIAL;
            (*Moves)[i].range = 4;
        }
    }
    *moveCount = count;
    fclose(fp);
}
//4-----------------------------------------------------Inıtialise Pokemon
void initializePokemon(Pokemon **Pokemons,int *pokemonCount,Type Types[18],Move Moves[],int moveCount){
    FILE *fp=fopen("pokemon.txt","r");
    char pokemonName[40], type1Name[20], type2Name[20];
    int hp,atk,def,spAtk,spDef,speed;
    int count=0;
    while (fscanf(fp, "%s %s %s %d %d %d %d %d %d", pokemonName, type1Name, type2Name, &hp, &atk, &def, &spAtk, &spDef, &speed) == 9){
        count++;
    }
    strcpy(noneType.name, "None");
    for (j = 0; j < 19; j++) {
        strcpy(noneType.effects[j].atkName, "None");
        if (j < 18) {
            strcpy(noneType.effects[j].defName, Types[j].name);
        } else {
            strcpy(noneType.effects[j].defName, "None");
        }
        noneType.effects[j].multiplier = 1.0f;
    }
    rewind(fp);
    strcpy((*Pokemons)[i].name, name);
        (*Pokemons)[i].types[0] = findType(Types, type1);
        if (strcmp(type2, "-") == 0) {
            (*Pokemons)[i].types[1] = noneType;
        } else {
            (*Pokemons)[i].types[1] = findType(Types, type2);
        }
        (*Pokemons)[i].maxHP = hp;
        (*Pokemons)[i].currentHP = hp;
        (*Pokemons)[i].attack = atk;
        (*Pokemons)[i].defense = def;
        (*Pokemons)[i].spAtk = spAtk;
        (*Pokemons)[i].spDef = spDef;
        (*Pokemons)[i].speed = speed;
    //___________4 farklı rastgele hareket seçimi_____
        for (j = 0; j < 4; j++) {
            do {
                isDuplicate = 0;
                randomIndex = rand() % moveCount;
                for (k = 0; k < j; k++) {
                    if (usedMoves[k] == randomIndex) {
                        isDuplicate = 1;
                    }
                }
            } while (isDuplicate == 1);
            usedMoves[j] = randomIndex;
            (*Pokemons)[i].moves[j] = Moves[randomIndex];
        }
    }
    *pokemonCount = count;
    fclose(fp);
}
//5------------------------------------------------------------Initialize
void initialize(Type Types[18],Move **Moves,int *moveCount,Pokemon **Pokemons,int *pokemonCount,Player *p1,Player *p2){
    int used1[6],used2[6];
    srand(time(NULL));
    initializeTypes(Types);
    initializeMoves(Moves,moveCount,Types);
    initializePokemon(Pokemons,pokemonCount,Types,*Moves,*moveCount);
    int i,k,randIndex, isDuplicate ;
    strcpy(p1->name,"Player 1");
    for (i = 0; i < 6; i++) {
        do {
            isDuplicate = 0;
            randIndex = rand() % (*pokemonCount);
            for (k = 0; k < i; k++) {
                if (used1[k] == randIndex) {
                    isDuplicate = 1;
                }
            }
        } while (isDuplicate == 1);
        used1[i] = randIndex;
        p1->Pokemons[i] =(*Pokemons)[randIndex];
    }
    strcpy(p2->name,"Player 2");
    for (i = 0; i < 6; i++) {
        do {
            isDuplicate = 0;
            randIndex = rand() % (*pokemonCount);
            for (k = 0; k < i; k++) {
                if (used2[k] == randIndex) {
                    isDuplicate = 1;
                }
            }
        } while (isDuplicate == 1);
        used2[i] = randIndex;
        p2->Pokemons[i] =(*Pokemons)[randIndex];
    
    //_______start point
    p1->position.x=0;
    p1->position.y=4;
    p2->position.x=9;   
    p2->position.y=4;
}
//6-------------------------------------------------------Calculate distance
int calculateDistance(Position pos1, Position pos2){
    int dx = pos1.x -pos2.x;
    int dy = pos1.y - pos2.y;
    if(dx <0){
        dx = -dx;
    }
    if(dy <0){
        dy = -dy;
    }
    return dx+dy;
}
//6-----------------------------------------------------------Print Board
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
//7------------------------------------------------------------Apply Damage
void applyDamage(Player *attaker,Pokemon *defender,int moveIndex,char text[120]){
    Pokemon *atkPk= &attacker->Pokemon[attacker->currentIndex];
    Pokemon *defPk= &defender->Pokemon[defender->currentIndex];
    Move selectedMove= atkPk->moves[moveIndex];
    int i,j,finDamage;
    int distance = calculateDistance(attacker->position,defender->position);
    float atkStat, defStat,damage,stab;
    if (distance >selectedMove.range) {//___________looks at the range
        printf("%s out of range! (distance: %d, range: %d)\n", selectedMove.name, distance, selectedMove.range);
        sprintf(text, "%s used %s and missed", atkPk->name, selectedMove.name);
        return;
    }
    if (selectedMove.category == PHYSICAL) {
        atkStat = (float)atkPk->attack;
        defStat = (float)defPk->defense;
    } else {
        atkStat = (float)atkPk->spAtk;
        defStat = (float)defPk->spDef;
    }
    damage=selectedMove.power * (atkStat/defStat);
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 19; j++) {
            if (strcmp(selectedMove.type.effects[j].defName, defPk->types[i].name) == 0) {
                damage = damage * selectedMove.type.effects[j].multiplier;
                break;
            }
        }
    }//____________stab___(Same type attack bonus)
    if (strcmp(selectedMove.type.name, atkPk->types[0].name) == 0 ||strcmp(selectedMove.type.name, atkPk->types[1].name) == 0) {
        stab = 1.5f;
    } else {
        stab = 1.0f;
    }
    damage=damage * stab;
    finDamage=(int)damage;
    defPk->currentHP = defPk->currentHP - finDamage;
    if (defPk->currentHP < 0) {
        defPk->currentHP = 0;
    }
    printf("%s used %s! %s took %d damage.\n", atkPk->name, selectedMove.name, defPk->name, finDamage);
    sprintf(text, "%s used %s (%d damage)", atkPk->name, selectedMove.name, finDamage);
}
//7----------------------------------------------------------------Round
void round(){
    
}
//------------------------------------------------------------------Game
void game(){
    
}
/*
1- Struct definitions---------------done
2- initializeTypes--------------done
3- initializeMoves (with dynamic allocation)--------tekrar kontrol
4- initializePokemons (with dynamic allocation-------tekrar kontrol
5- initialize------ekrar kontrol
6- printBoard and calculateDistance---------------done?tekrar kontrol et 
7- round and applyDamage-------------
8- game with the battle history------------
9- freeMemory and memory leak fixes---------
F- Scanned report------------
*/
s
