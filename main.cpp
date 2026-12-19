#include <cstddef>
#include <cstdlib>
#include <iostream>
#include <sys/mman.h>
#include <unistd.h>

typedef struct Block {
  std::size_t size;
  bool free;
  Block *next;
} Block;

void *arena_alloc(Block *block, size_t size) {
  // Block is just a linked list so set b to be the next item
  // At every iteration of the for loop
  // Check b isn't nullptr to avoid segfaults
  for (Block *b = block; b != nullptr; b = b->next) {
    // First fit search    (+sizeof(block) to take into account headers)
    if (b->free && b->size + sizeof(*block) >= size) {
      b->free = false;
      // Return a pointer to the first usable byte of payload
      // after the headers
      return reinterpret_cast<void *>(b + 1);
    }
  }

  return nullptr;
}

void coalesce_next(Block *b) {
  // Avoid segfaults
  if (b->next == nullptr) {
    return;
  }

  // Take blocks next to each other and turn them into
  // one if they are free
  // if block is free and the next one is free merge
  // the second block's payload size into the first
  // one
  if (b->free == true && b->next != nullptr && b->next->free == true) {
    Block *next_b = b->next;
    b->size += next_b->size + sizeof(*next_b);
    b->next = next_b->next;
    coalesce_next(b);
  } else {
    coalesce_next(b->next);
  }
}

void arena_free(void *ptr) {
  // Get the header of the ptr void and set it to be free
  Block *h = (Block *)((char *)ptr - sizeof(Block));
  h->free = true;
}

int main(void) {
  std::size_t page_size = sysconf(_SC_PAGESIZE);
  std::size_t size = page_size * 16;
  int fd;

  void *mem = mmap(mem, size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
  if (mem == MAP_FAILED) {
    exit(EXIT_FAILURE);
  }

  Block *heap = reinterpret_cast<Block *>(mem);
  void *allocated = arena_alloc(heap, 16);

  std::cout << allocated << std::endl;

  arena_free(allocated);
  coalesce_next(heap);

  exit(EXIT_SUCCESS);
}
