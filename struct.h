#ifndef STRUCTS_H
#define STRUCTS_H
//-----------------------------Typeeffect
typedef struct{
    char atkName[];
    char defName[];
    float multiplier[];
}TypeEffect;
//-----------------------------Type
typedef struct{
    char name[];
    TypeEffect effect[19];
}Type;
//----------------------------category
typedef enum{
    SPECIAL,
    PHYSICAL
}Category;
//-----------------------------Move
typedef struck{
    char name[];
    Type type[];
    Category category;
    int power;
    int range;
}Move;
//-----------------------------Pos
typedef struct{
    int x;// 0-9 soldan sağa
    int y;// 0-9 yukarıdan aşağı
}Position;
//-----------------------------Pokemon
typedef struct{
    char name[];
    Type types[2];
    int maxHP;
    int currentHP:
    int attack;
    int defense;
    int spATK;
    int spDEF;
    int speed;
    Move moves[4];
}Pokemon;
//-----------------------------Player
typedef struct{
    char name[];
    pokemon pokemons[6];
    int currentIndex;
    Position positions[];
}Player;
//---------------------------RoundLog
typedef struct{
    int roundNumber;
    char summary[200];
}RoundLog;

#endif
