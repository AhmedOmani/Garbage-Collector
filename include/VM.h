#pragma once

#include "Object.h"
#include "GCStats.h"

#define STACK_SIZE 10000000

typedef struct vm {
    Object* stack[STACK_SIZE];
    Object* firstObject;
    int stackSize;
    int numObjects;
    int maxObjects;
    GCStats stats;
} VM;

VM* newVM();
void freeVM(VM* vm);

//Stack operations managed by VM
void push(VM* vm, Object* object);
Object* pop(VM* vm);

//Object operations managed by VM
Object* createObject(VM *vm , ObjectType type);
void pushInt(VM* vm , int value);
Object* pushPair(VM* vm); // we still need sure why pushPair must return Object* not void function

