#pragma once 

#include "VM.h"
#include "Object.h" 

void gc(VM* vm) ;
void markAll(VM* vm) ;
void mark(Object* object , GCStats* stats);
void sweep(VM* vm);