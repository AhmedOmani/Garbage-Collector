# Garbage Collector

A Mark-and-Sweep garbage collector written in C.

Built to understand how managed languages (Java, C#, Go, Python) handle memory behind the scenes. The same foundational algorithm that powered early Ruby, Lua, and sits under every modern GC implementation.

Inspired by Bob Nystrom's [Baby's First Garbage Collector](https://journal.stuffwithstuff.com/2013/12/08/babys-first-garbage-collector/).

## How It Works

The system has three parts:

- **Object** — A tagged union (`INT` or `PAIR`) with a mark bit and a `next` pointer for the allocation list
- **VM** — A virtual machine with a stack that serves as the GC root set
- **GC** — Mark phase walks from roots and marks reachable objects. Sweep phase frees everything else

```
mark phase:   start from stack → follow pointers → mark alive objects
sweep phase:  walk allocation list → free unmarked → reset marks
```

## Project Structure

```
include/
  Object.h      — Object type definitions (INT, PAIR)
  VM.h          — Virtual machine struct and API
  GC.h          — Garbage collector interface
  GCStats.h     — Per-cycle and lifetime instrumentation stats
src/
  VM.c          — VM lifecycle, stack operations, object allocation
  GC.c          — Mark, sweep, and timing instrumentation
  main.c        — Test scenarios and stress test
```

## Build & Run

```bash
cd src
gcc main.c VM.c GC.c -o main
./main
```

## Tests

Five correctness scenarios and one stress test:

| Test | What it verifies |
|---|---|
| 1. Preserve stack objects | Objects on the stack survive collection |
| 2. Collect unreachable | Popped objects are freed |
| 3. Pairs keep children alive | Objects reachable through pairs survive |
| 4. Nested pairs (binary tree) | Deep reachability works |
| 5. Handle cycles | Circular references don't cause infinite loops |
| Stress test | 5M allocations with GC overhead measurement |

## Stress Test Results

5,000,000 allocations:

```
GC runs:           24
Max GC pause:      60 ms
Total GC time:     142 ms
Total runtime:     353 ms
GC overhead:       40.2%
```

The 60ms Stop-The-World pause is the same class of problem [Discord described](https://discord.com/blog/why-discord-is-switching-from-go-to-rust) when migrating from Go to Rust.

## References

- [Baby's First Garbage Collector](https://journal.stuffwithstuff.com/2013/12/08/babys-first-garbage-collector/) — Bob Nystrom
- [Why Discord is Switching from Go to Rust](https://discord.com/blog/why-discord-is-switching-from-go-to-rust) — Discord Engineering
