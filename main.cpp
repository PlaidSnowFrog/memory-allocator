#include <cstddef>
#include <cstdlib>
#include <sys/mman.h>
#include <unistd.h>
#include <vector>

typedef struct Block {
	std::size_t size;
	bool free;
	Block* next;
} Block;

int main(void) {
	std::size_t page_size = sysconf(_SC_PAGESIZE);
	std::size_t size = page_size * 16;
	int fd;

	void* mem = mmap(mem, size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
	if (mem == MAP_FAILED) {
		exit(EXIT_FAILURE);
	}

	Block* heap = reinterpret_cast<Block*>(mem);


	exit(EXIT_SUCCESS);
}

void* alloc(Block* block, size_t size) {
	// Block is just a linked list so set b to be the next item
	// At every iteration of the for loop
	// Check b isn't nullptr to avoid segfaults
	for (Block* b = block; b != nullptr; b = b->next) {
		// First fit search    (+sizeof(block) to take into account headers)
		if (b->free && b->size + sizeof(block) >= size) {
			b->free = false;
			// Return a pointer to the first usable byte of payload
			// after the headers
			return reinterpret_cast<void*>(b + 1);
		}
	}

	return nullptr;
}

void free(Block* block, size_t size) {
	for (Block* b = block; b != nullptr; b = b->next) {
		for (int i = 0; i < size; i++) {
			b->free = true;
		}
	}
}