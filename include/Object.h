#pragma once 

typedef enum { OBJ_INT , OBJ_PAIR } ObjectType;

typedef struct sObject {
    ObjectType type;
    int marked ;
    struct sObject* next ;
    union {
        int value ; /* OBJ_INT */
        
        //Composite design pattern
        struct { /* OBJ_PAIR */
            struct sObject* head;
            struct sObject* tail;
        };
    };
} Object ;