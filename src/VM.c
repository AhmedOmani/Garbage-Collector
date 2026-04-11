#include "../include/VM.h"
#include "../include/GC.h"
#include <stdlib.h>
#include <assert.h>
#include <stdio.h>

VM* newVM() {
    VM* vm = malloc(sizeof(VM));
    vm->stackSize = 0;
    vm->firstObject = NULL;
    vm->numObjects = 0;
    vm->maxObjects = 8;
    vm->stats.gcRuns = 0;
    vm->stats.totalFreed = 0;
    vm->stats.objectsVisited = 0;
    vm->stats.objectsFreed = 0;
    vm->stats.markTime = 0;
    vm->stats.sweepTime = 0;
    vm->stats.totalPause = 0;
    return vm;
}

void freeVM(VM* vm) {
    vm->stackSize = 0;
    gc(vm);
    free(vm);
}

void push(VM* vm , Object* object) {
    assert(vm->stackSize < STACK_SIZE);
    vm->stack[vm->stackSize] = object;
    vm->stackSize++;
}

Object* pop (VM* vm) {
    vm->stackSize--;
    Object* object = vm->stack[vm->stackSize];
    return object;
}

Object* createObject(VM* vm , ObjectType type) {
    if (vm->numObjects == vm->maxObjects) {
        gc(vm);
    }
    Object* object = malloc(sizeof(Object));
    object->type = type;
    object->marked = 0;
    object->next = vm->firstObject;
    vm->firstObject = object;
    vm->numObjects++;
    return object;
}

void pushInt(VM* vm , int value) {
    Object* object = createObject(vm , OBJ_INT);
    object->value = value;
    push(vm, object);
}

Object* pushPair(VM* vm) {
    Object* object = createObject(vm , OBJ_PAIR);
    object->tail = pop(vm);
    object->head = pop(vm);
    push(vm, object);
    return object;
}