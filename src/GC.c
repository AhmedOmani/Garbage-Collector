#include "../include/GC.h"
#include <bits/time.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

static double now_ms() {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec * 1000.0 + ts.tv_nsec / 1000000.0;
}

void printObject(Object* object) {
    switch (object->type) {
        case OBJ_INT:
            printf("%d\n" , object->value);
            break;
        case OBJ_PAIR:
            printf("(");
            printObject(object->head);
            printf(", ");
            printObject(object->tail);
            printf(")\n");
            break;
    }
}

void gc(VM* vm) {

    int objectsBefore = vm->numObjects;
    vm->stats.gcRuns++;

    vm->stats.objectsVisited = 0;
    vm->stats.objectsFreed = 0;

    double gcStart = now_ms();

    double markStart = now_ms();
    markAll(vm);
    vm->stats.markTime = now_ms() - markStart;
    
    double sweepStart = now_ms();
    sweep(vm);
    vm->stats.sweepTime = now_ms() - sweepStart;

    vm->stats.totalPause = now_ms() - gcStart;
    vm->stats.maxPause = vm->stats.maxPause > vm->stats.totalPause ? vm->stats.maxPause : vm->stats.totalPause;
    vm->stats.totalGCTime += vm->stats.totalPause;
    vm->stats.objectsFreed = objectsBefore - vm->numObjects;
    vm->stats.totalFreed += vm->stats.objectsFreed;
    vm->maxObjects = vm->numObjects == 0 ? 8 : vm->numObjects * 2;

    //Benchmark each cycle (gc call)
    if (vm->stats.verbose) {
        printf("--- GC #%d ---\n", vm->stats.gcRuns);
        printf("  Mark:  visited %d objects in %.4f ms\n", vm->stats.objectsVisited, vm->stats.markTime);
        printf("  Sweep: freed %d, kept %d, in %.4f ms\n", vm->stats.objectsFreed, vm->numObjects, vm->stats.sweepTime);
        printf("  Total pause: %.4f ms\n", vm->stats.totalPause);
        printf("  Heap: %d live, threshold now %d\n\n", vm->numObjects, vm->maxObjects);
    }
} 

void markAll(VM * vm) {
    for (int i = 0 ; i < vm->stackSize ; i++) {
        mark(vm->stack[i], &vm->stats);
    }
}

void mark(Object* object, GCStats* stats) {
    if (object->marked == 1) return;
    object->marked = 1;
    stats->objectsVisited++;
    if (object->type == OBJ_PAIR) {
        mark(object->head, stats);
        mark(object->tail, stats);
    }
}

void sweep(VM* vm) {

    Object** object = &vm->firstObject;
    while(*object) {
        if (!(*object)->marked) {
            Object* unreached = *object;
            *object = unreached->next;
            free(unreached);
            vm->numObjects--;
        } 
        else {
            (*object)->marked = 0;
            object = &(*object)->next;
        }
    }

}