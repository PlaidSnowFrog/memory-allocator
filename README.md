# Minimal Memory Allocator

An educational C++17 project exploring how a small memory allocator can manage a fixed-size arena using block headers and an intrusive singly linked list.

> **Status:** Work in progress. This is a learning and portfolio project, not a production-ready replacement for `malloc` and `free`.

## Motivation

The goal is to understand what a memory allocator does beneath the usual library interface: locating suitable memory, recording block metadata, returning memory to the pool, and reducing fragmentation by combining neighboring free blocks.

## Intended design

- **Arena:** a fixed region of memory intended to be obtained with `mmap`.
- **Block header:** stores the payload size, whether the block is free, and a pointer to the next block.
- **Allocation:** a first-fit search through the block list.
- **Deallocation:** marking the corresponding block header as free.
- **Coalescing:** combining physically adjacent free blocks into one larger block.

The intended memory layout is:

```text
[ block header | payload ][ block header | payload ][ block header | payload ]
```

The intended meaning of `size` is the number of **payload bytes**, excluding the header. When block A immediately precedes block B and both are free, A can absorb B's payload and header. A's `next` pointer then skips B. Checking A again afterward allows a chain of any number of free blocks to collapse into one.

## Current progress

- [x] Define block metadata and linked-list relationships.
- [x] Prototype a first-fit traversal.
- [x] Mark blocks as free through their headers.
- [x] Develop the recursive merge, advance, and stopping logic for coalescing.
- [ ] Complete reliable `mmap` and initial-arena setup.
- [ ] Split free blocks during allocation and preserve the unused remainder.
- [ ] Make size calculations and alignment requirements consistent.
- [ ] Integrate coalescing with `arena_free()`.
- [ ] Add automated tests and an end-to-end usage example.

## Technical notes

Coalescing is valid only for blocks that are **physically adjacent in memory**. List order alone is insufficient unless the allocator enforces that invariant wherever blocks are created or split.

The recursive coalescer is useful as a learning exercise, but its stack usage grows with the number of blocks and merges. An iterative implementation may be a better final design for long lists.

Header-size calculations must use the size of the `Block` type, not the size of a pointer to a block.

## What this project demonstrates

- C++ pointer arithmetic and manual memory management.
- Intrusive linked-list design.
- First-fit allocation and fragmentation tradeoffs.
- The difference between logical list adjacency and physical memory adjacency.
- Recursive versus iterative approaches to linked-list algorithms.
- The importance of explicit invariants and edge-case testing in systems code.
