#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "structs.h"
#include "functions.h"

Type findType(Type Types[18], char name[40]){
    int i;
    for (i = 0; i < 18; i++){
        if (strcmp(Types[i].name, name)==0){
            return Types[i];
        }
    }
    return Types[0];
}
int hasAlivePokemon(Player *p){
    int i;
    for (i = 0; i < 6; i++) {
        if (p->pokemons[i].currentHP > 0) {
            return 1;
        }
    }
    return 0;
}
//2------------------------------------------------Initialize Types
void initializeTypes(Type Types[18]){
    FILE *fp = fopen("types.txt","r");
    int i,j;
    if(fp == NULL){
        exit(1);
    }
    for (i =0; i <18; i++){
        if(fscanf(fp, "%s",Types[i].name)!=1){
            fclose(fp);
            exit(1);
        }
        for (j = 0; j < 18; j++){
            strcpy(Types[i].effects[j].atkName, Types[i].name);
            if(fscanf(fp, "%s %f", Types[i].effects[j].defName, &Types[i].effects[j].multiplier) != 2){
                fclose(fp);
                exit(1);
            }
        }
        strcpy(Types[i].effects[18].atkName, Types[i].name);
        strcpy(Types[i].effects[18].defName, "None");
        Types[i].effects[18].multiplier = 1.0f;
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
    if(*Moves == NULL){
        fclose(fp);
        exit(1);
    }
    rewind(fp);

    for(i = 0; i < count; i++) {
        fscanf(fp,"%s %s %s %f",moveName,typeName,categoryName,&power);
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
    char pokemonName[40], type1Name[40], type2Name[40];
    int usedMoves[4];
    int hp,atk,def,spAtk,spDef,speed, i,j,k, randomIndex,isDuplicate;
    Type noneType;
    int count=0;
    if(fp == NULL){
        exit(1);
    }
    while (fscanf(fp, "%s %s %s %d %d %d %d %d %d", pokemonName, type1Name, type2Name, &hp, &atk, &def, &spAtk, &spDef, &speed) == 9){
        count++;
    }
    *Pokemons=(Pokemon *)malloc(count * sizeof(Pokemon));
    if(*Pokemons == NULL){
        fclose(fp);
        exit(1);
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
    for(i = 0; i < count; i++) {
        if(fscanf(fp, "%s %s %s %d %d %d %d %d %d", pokemonName, type1Name, type2Name, &hp, &atk, &def, &spAtk, &spDef, &speed) != 9){
            fclose(fp);
            exit(1);
        }
        strcpy((*Pokemons)[i].name, pokemonName);
        (*Pokemons)[i].types[0] = findType(Types, type1Name);
        if(strcmp(type2Name, "-") == 0){
            (*Pokemons)[i].types[1] = noneType;
        }else{
            (*Pokemons)[i].types[1] = findType(Types, type2Name);
        }
        (*Pokemons)[i].maxHP = hp;
        (*Pokemons)[i].currentHP = hp;
        (*Pokemons)[i].attack = atk;
        (*Pokemons)[i].defense = def;
        (*Pokemons)[i].spAtk = spAtk;
        (*Pokemons)[i].spDef = spDef;
        (*Pokemons)[i].speed = speed;
        //___________4 farklı rastgele hareket seçimi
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
        p1->pokemons[i] =(*Pokemons)[randIndex];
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
        p2->pokemons[i] =(*Pokemons)[randIndex];
    }
    p1->currentIndex =0;
    p2->currentIndex =0;
    //_______start point
    p1->positions.x=0;
    p1->positions.y=4;
    p2->positions.x=9;   
    p2->positions.y=4;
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
    board[p1->positions.y][p1->positions.x] = '1';
    board[p2->positions.y][p2->positions.x] = '2';
  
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
    pokemon1 = &p1->pokemons[p1->currentIndex];
    pokemon2 = &p2->pokemons[p2->currentIndex];

    printf("1: %s HP: %d/%d Position:(%d ,%d)\n", pokemon1->name, pokemon1->currentHP, pokemon1->maxHP, p1->positions.x, p1->positions.y);
    printf("2: %s HP: %d/%d Position:(%d,%d)\n", pokemon2->name, pokemon2->currentHP, pokemon2->maxHP, p2->positions.x, p2->positions.y);
    printf("Distance: %d\n\n", calculateDistance(p1->positions, p2->positions));
}
//7------------------------------------------------------------Apply Damage
void applyDamage(Player *attacker,Player *defender,int moveIndex,char text[120]){
    Pokemon *atkPk= &attacker->pokemons[attacker->currentIndex];
    Pokemon *defPk= &defender->pokemons[defender->currentIndex];
    Move selectedMove= atkPk->moves[moveIndex];
    int i,j,finDamage;
    float atkStat, defStat,damage,stab;
    int distance = calculateDistance(attacker->positions,defender->positions);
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
void round(Player *p1,Player *p2 ,int roundNumber,RoundLog *log){
    int order[2];
    int i, j, k, turn,enemy, nextPokeIdx,dist, valid;
    int fainted[2]={0, 0} ,action[2]={0, 0} ,detail[2]={0, 0};
    char part[2][120];
    Position target[2] = {{0, 0}, {0, 0}};
    Player *players[2] = {p1, p2};
    part[0][0] = '\0';
    part[1][0] = '\0';
    printf("_____________Round %d__________________\n", roundNumber);
    printBoard(p1,p2);
    for (i = 0; i < 2; i++) {//action sellection
        do {
            printf("%s:\n1 - Attack\n2 - Change Pokemon\n3 - Move\nChoice: ", players[i]->name);
            if (scanf("%d",&action[i]) != 1) {
                exit(1);
            }
        } while (action[i] < 1 || action[i] > 3);
    }
    for(i= 0;i<2; i++){
        enemy = 1-i;
        printf("\n%s (%s)\n", players[i]->name, players[i]->pokemons[players[i]->currentIndex].name);
        if (action[i]== 1) {//atk
            for (j = 0; j< 4; j++) {
                printf("%d - %s (range %d)\n", j+1,players[i]->pokemons[players[i]->currentIndex].moves[j].name,players[i]->pokemons[players[i]->currentIndex].moves[j].range);
            }
            do {
                printf("Select a move: ");
                if (scanf("%d", &detail[i]) !=1) {
                    exit(1);
                }
            } while (detail[i] <1 || detail[i] >4);
            detail[i]--;
        }else if (action[i] == 2) {//swich
            for (j = 0; j < 6; j++) {
                if (players[i]->pokemons[j].currentHP > 0) {
                    printf("%d - %s\n", j+1 , players[i]->pokemons[j].name);
                }
            }
            do {
                printf("Select a Pokemon to switch: ");
                if (scanf("%d", &detail[i]) != 1) {
                    exit(1);
                }
            } while (detail[i] < 1 || detail[i] > 6 || players[i]->pokemons[detail[i] - 1].currentHP <= 0);
            detail[i]--;
        } else {//move
            valid = 0;
            while (valid == 0) {
                printf("Enter target coordinate x and y: ");
                if (scanf("%d %d", &target[i].x, &target[i].y) != 2) {
                    exit(1);
                }
                dist = calculateDistance(players[i]->positions, target[i]);
                if (target[i].x >= 0 && target[i].x <= 9 && target[i].y >= 0 && target[i].y <= 9 &&!(target[i].x == players[enemy]->positions.x && target[i].y == players[enemy]->positions.y) &&dist >= 1 && dist <= 3) {
                    valid = 1;
                } else {
                    printf("Try another coordinate \n");
                }
            }
        }
    }
    for(i=0; i <2 ;i++){//apply pokemon swich
        if(action[i]==2){
            sprintf(part[i],"%s swiched to %s",players[i]->pokemons[players[i]->currentIndex].name,players[i]->pokemons[detail[i]].name);
            players[i]->currentIndex  = detail[i];        
        }
    }
    if(p1->pokemons[p1->currentIndex].speed >= p2->pokemons[p2->currentIndex].speed){
        order[0]=0;
        order[1]=1;
    }else{
        order[0]=1;
        order[1]=0;
    }
    for(turn =0;turn<2;turn++){//apply moves
        i = order[turn];
        enemy =1 -i;
        if(action[i]==3){
            if(target[i].x == players[enemy]->positions.x && target[i].y == players[enemy]->positions.y){
                sprintf(part[i], "%s could not move", players[i]->pokemons[players[i]->currentIndex].name);
            }else{
                players[i]->positions=target[i];
                sprintf(part[i], "%s moved to (%d,%d)", players[i]->pokemons[players[i]->currentIndex].name, target[i].x, target[i].y);
            }
        }
    }
    for(turn =0;turn<2;turn++){//apply attacks
        i =order[turn];
        enemy=1-i;
        if(action[i]==1){
            if(fainted[i]==1){
                sprintf(part[i],"%s couldnt attack (fainted)",players[i]->name);
            }else{
                applyDamage(players[i], players[enemy],detail[i],part[i]);
                if(players[enemy]->pokemons[players[enemy]->currentIndex].currentHP <=0){
                    fainted[enemy]=1;
                    printf("%s fainted...\n",players[enemy]->pokemons[players[enemy]->currentIndex].name);
                    for(k = 1;k <6; k++){
                        nextPokeIdx = (players[enemy]->currentIndex +k) % 6;
                        if(players[enemy]->pokemons[nextPokeIdx].currentHP >0){
                            players[enemy]->currentIndex=nextPokeIdx;
                            break;
                        }
                    }
                }
            }
        }
    }
    log->roundNumber=roundNumber;
    sprintf(log->summary, "%.95s - %.95s", part[0], part[1]); 
}
//8------------------------------------------------------------------Game
void game(Player *p1,Player *p2){
    RoundLog *history=NULL;
    RoundLog *temp;
    int roundCount=0, i;
    while(hasAlivePokemon(p1) && hasAlivePokemon(p2)){
        temp=(RoundLog *)realloc(history, (roundCount + 1) * sizeof(RoundLog));
        if (temp == NULL){
            free(history);
            exit(1);
        }
        history=temp;
        round(p1, p2,roundCount + 1,&history[roundCount]);
        roundCount++;
    }
    if (hasAlivePokemon(p1)) {
        printf("\nWinner: %s!\n", p1->name);
    } else {
        printf("\nWinner: %s!\n", p2->name);
    }
    printf("\n___________________Battle History___________\n");
    for (i = 0; i < roundCount; i++) {
        printf("Round %d: %s\n", history[i].roundNumber, history[i].summary);
    }
    free(history);
    history = NULL;
}
//8------------------------------------------------------------------freeMemory
void freeMemory(Move **Moves, Pokemon **Pokemons) {
    free(*Moves);
    free(*Pokemons);
    *Moves = NULL;
    *Pokemons = NULL;
}
