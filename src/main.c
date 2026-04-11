#include <stdio.h>
#include "../include/VM.h"
#include "../include/GC.h"
#include <time.h>

static double now_ms() {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec * 1000.0 + ts.tv_nsec / 1000000.0;
}

void test1() {
    printf("\n--- Test 1: Preserve stack objects ---\n");
    VM* vm = newVM();
    pushInt(vm, 1);
    pushInt(vm, 2);
    printf("Stack has 2 ints, both reachable\n");
    gc(vm);
    printf("Expected: 0 collected, 2 remaining\n\n");
    freeVM(vm);
}

void test2() {
    printf("\n--- Test 2: Collect unreachable objects ---\n");
    VM *vm = newVM();
    pushInt(vm , 1);
    pushInt(vm , 2);
    pop(vm);
    pop(vm);
    printf("Pushed 2 , poped both — 2 objects in heap, 0 roots\n");
    gc(vm);
    printf("Expected: 2 collected, 0 remaining\n\n");
    freeVM(vm);
}

void test3() {
    printf("\n--- Test 3: Pairs keep children reachable ---\n");
    VM* vm = newVM();
    pushInt(vm , 1);
    pushInt(vm , 2);
    pushPair(vm);
    printf("1 pair on stack, 2 ints reachable through it\n");
    gc(vm);
    printf("Expected: 0 collected, 3 remaining\n\n");
    freeVM(vm);
}

void test4() {
    printf("\n--- Test 4: Nested pairs (binary tree) ---\n");
    VM *vm = newVM();
    pushInt(vm , 1);
    pushInt(vm , 2);
    pushPair(vm);
    pushInt(vm , 3);
    pushInt(vm , 4);
    pushPair(vm);
    pushPair(vm);
    printf("Binary tree: 4 ints , 3 pairs = 7 objects, all reachable\n");
    gc(vm);
    printf("Expected: 0 collected, 7 remaining\n\n");
    freeVM(vm);
}

void test5() {
    printf("\n--- Test 5: Handle cycles ---\n");
    VM* vm = newVM();
    pushInt(vm, 1);
    pushInt(vm, 2);
    Object* a = pushPair(vm);
    pushInt(vm, 3);
    pushInt(vm, 4);
    Object* b = pushPair(vm);
    a->tail = b;
    b->tail = a;
    printf("Cycle created. INT(2) and INT(4) are now unreachable\n");
    gc(vm);
    printf("Expected: 2 collected (INT 2 and 4), 4 remaining\n\n");
}

void stressTest() {
    printf("\n=== STRESS TEST: 5,000,000 allocations ===\n");
    VM* vm = newVM();
    vm->stats.verbose = 0;  

    double start = now_ms();  
    for (int i = 0; i < 5000000; i++) {
        pushInt(vm, i);

        if (i % 5 == 4) {
            pushPair(vm);
        }

        if (i % 10 == 9) {
            pop(vm);
        }
    }

    double totalTime = now_ms() - start;

    printf("\n--- STRESS TEST RESULTS ---\n");
    printf("  Total allocations: 5,000,000\n");
    printf("  GC runs:           %d\n", vm->stats.gcRuns);
    printf("  Total freed:       %d\n", vm->stats.totalFreed);
    printf("  Objects alive:     %d\n", vm->numObjects);
    printf("  Max GC pause:      %.4f ms\n", vm->stats.maxPause);
    printf("  Total GC time:     %.4f ms\n", vm->stats.totalGCTime);
    printf("  Total runtime:     %.4f ms\n", totalTime);
    printf("  GC overhead:       %.1f%%\n", (vm->stats.totalGCTime / totalTime) * 100.0);

    freeVM(vm);
}

int main() {
    stressTest();
}