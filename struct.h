#ifndef STRUCTS_H
#define STRUCTS_H
 
//-----------------------------Typeeffect
typedef struct{
    char atkName[40];
    char defName[40];
    float multiplier;
}TypeEffect;
//-----------------------------Type
typedef struct{
    char name[40];
    TypeEffect effects[19];
}Type;
//----------------------------move category
typedef enum{
    SPECIAL,
    PHYSICAL
}Category;
//-----------------------------Move
typedef struct{
    char name[40];
    Type type;
    Category category;
    float power;
    int range;
}Move;
//-----------------------------Pos
typedef struct{
    int x;// 0-9 sol to sağa
    int y;// 0-9 yukarı to aşağı
}Position;
//-----------------------------Pokemon
typedef struct{
    char name[40];
    Type types[2];
    int maxHP;
    int currentHP;
    int attack;
    int defense;
    int spAtk;
    int spDef;
    int speed;
    Move moves[4];
}Pokemon;
//-----------------------------Player
typedef struct{
    char name[40];
    Pokemon pokemons[6];
    int currentIndex;
    Position positions;
}Player;
//---------------------------RoundLog
typedef struct{
    int roundNumber;
    char summary[200];
}RoundLog;

#endif
